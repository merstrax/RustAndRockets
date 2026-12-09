// Fill out your copyright notice in the Description page of Project Settings.


#include "Widgets/OptionsWidget.h"
#include "Widgets/BindingsPanel.h"
	
#include "Blueprint/WidgetTree.h"
#include "Components/Button.h"
#include "Components/CheckBox.h"
#include "Components/ComboBoxString.h"
#include "Components/HorizontalBox.h"
#include "Components/HorizontalBoxSlot.h"
#include "Components/ScrollBox.h"
#include "Components/ScrollBoxSlot.h"
#include "Components/SpinBox.h"
#include "Components/TextBlock.h"
#include "Components/WidgetSwitcher.h"
#include "GameFramework/GameUserSettings.h"
#include "Kismet/KismetSystemLibrary.h"

#define LOCTEXT_NAMESPACE "OptionsWidget"

namespace
{
	struct FVideoQualitySetting
	{
		FText Label;
		int32 (UGameUserSettings::*GetValue)() const;
		void (UGameUserSettings::*SetValue)(int32);
	};

	const TArray<FVideoQualitySetting>& GetQualitySettings()
	{
		static const TArray<FVideoQualitySetting> Settings =
		{
			{ LOCTEXT("ViewDistance", "View Distance"),
				&UGameUserSettings::GetViewDistanceQuality,
				&UGameUserSettings::SetViewDistanceQuality },
			{ LOCTEXT("Shadows", "Shadows"),
				&UGameUserSettings::GetShadowQuality,
				&UGameUserSettings::SetShadowQuality },
			{ LOCTEXT("GlobalIllumination", "Global Illumination"),
				&UGameUserSettings::GetGlobalIlluminationQuality,
				&UGameUserSettings::SetGlobalIlluminationQuality },
			{ LOCTEXT("Reflections", "Reflections"),
				&UGameUserSettings::GetReflectionQuality,
				&UGameUserSettings::SetReflectionQuality },
			{ LOCTEXT("AntiAliasing", "Anti-Aliasing"),
				&UGameUserSettings::GetAntiAliasingQuality,
				&UGameUserSettings::SetAntiAliasingQuality },
			{ LOCTEXT("Textures", "Textures"),
				&UGameUserSettings::GetTextureQuality,
				&UGameUserSettings::SetTextureQuality },
			{ LOCTEXT("Effects", "Effects"),
				&UGameUserSettings::GetVisualEffectQuality,
				&UGameUserSettings::SetVisualEffectQuality },
			{ LOCTEXT("PostProcessing", "Post Processing"),
				&UGameUserSettings::GetPostProcessingQuality,
				&UGameUserSettings::SetPostProcessingQuality },
			{ LOCTEXT("Shading", "Shading"),
				&UGameUserSettings::GetShadingQuality,
				&UGameUserSettings::SetShadingQuality }
		};

		return Settings;
	}

	void AddQualityOptions(UComboBoxString* Combo)
	{
		Combo->AddOption(TEXT("Low"));
		Combo->AddOption(TEXT("Medium"));
		Combo->AddOption(TEXT("High"));
		Combo->AddOption(TEXT("Epic"));
	}
}

void UOptionsWidget::NativeConstruct()
{
	Super::NativeConstruct();

	SaveButton->OnClicked.AddUniqueDynamic(this, &UOptionsWidget::SaveVideoSettings);
	DiscardButton->OnClicked.AddUniqueDynamic(this, &UOptionsWidget::DiscardVideoSettings);
	DefaultButton->OnClicked.AddUniqueDynamic(this, &UOptionsWidget::RestoreVideoDefaults);

	VideoSettingsButton->OnClicked.AddUniqueDynamic(this, &UOptionsWidget::ShowVideoSettings);
	AudioSettingsButton->OnClicked.AddUniqueDynamic(this, &UOptionsWidget::ShowAudioSettings);
	ControlSettingsButton->OnClicked.AddUniqueDynamic(this, &UOptionsWidget::ShowControlSettings);

	if (!ResolutionCombo)
	{
		BuildVideoControls();
	}

	if (!BindingsPanel)
	{
		BindingsPanel = NewObject<UBindingsPanel>(this);
	}

	BindingsPanel->Initialize(this, ControlScrollBox, BindingsMappingContexts, KeyTextures);

	RefreshVideoControls(UGameUserSettings::GetGameUserSettings());
	ShowVideoSettings();
}

void UOptionsWidget::BuildVideoControls()
{
	VideoScrollBox->ClearChildren();

	const auto AddRow = [this](const FText& Label, UWidget* Control)
	{
		UHorizontalBox* Row = WidgetTree->ConstructWidget<UHorizontalBox>();
		UTextBlock* LabelWidget = WidgetTree->ConstructWidget<UTextBlock>();
		LabelWidget->SetText(Label);

		UHorizontalBoxSlot* LabelSlot = Row->AddChildToHorizontalBox(LabelWidget);
		LabelSlot->SetSize(FSlateChildSize(ESlateSizeRule::Fill));
		LabelSlot->SetVerticalAlignment(VAlign_Center);
		LabelSlot->SetPadding(FMargin(0.0f, 0.0f, 24.0f, 0.0f));

		UHorizontalBoxSlot* ControlSlot = Row->AddChildToHorizontalBox(Control);
		ControlSlot->SetSize(FSlateChildSize(ESlateSizeRule::Fill));
		ControlSlot->SetVerticalAlignment(VAlign_Center);

		UScrollBoxSlot* RowSlot = CastChecked<UScrollBoxSlot>(VideoScrollBox->AddChild(Row));
		RowSlot->SetPadding(FMargin(16.0f, 8.0f));
	};

	ResolutionCombo = WidgetTree->ConstructWidget<UComboBoxString>();
	UKismetSystemLibrary::GetSupportedFullscreenResolutions(Resolutions);

	Resolutions.RemoveAll([](const FIntPoint& Resolution)
	{
		return Resolution.X <= 0 || Resolution.Y <= 0;
	});

	Resolutions.Sort([](const FIntPoint& A, const FIntPoint& B)
	{
		return A.X == B.X ? A.Y > B.Y : A.X > B.X;
	});

	for (const FIntPoint& Resolution : Resolutions)
	{
		ResolutionCombo->AddOption(FString::Printf(TEXT("%d x %d"), Resolution.X, Resolution.Y));
	}

	AddRow(LOCTEXT("Resolution", "Resolution"), ResolutionCombo);

	WindowModeCombo = WidgetTree->ConstructWidget<UComboBoxString>();
	WindowModeCombo->AddOption(TEXT("Fullscreen"));
	WindowModeCombo->AddOption(TEXT("Borderless"));
	WindowModeCombo->AddOption(TEXT("Windowed"));
	AddRow(LOCTEXT("WindowMode", "Window Mode"), WindowModeCombo);

	VSyncCheckBox = WidgetTree->ConstructWidget<UCheckBox>();
	AddRow(LOCTEXT("VSync", "VSync"), VSyncCheckBox);

	FrameRateSpinBox = WidgetTree->ConstructWidget<USpinBox>();
	FrameRateSpinBox->SetMinValue(0.0f);
	FrameRateSpinBox->SetMaxValue(1000.0f);
	FrameRateSpinBox->SetMinSliderValue(0.0f);
	FrameRateSpinBox->SetMaxSliderValue(240.0f);
	FrameRateSpinBox->SetDelta(1.0f);
	AddRow(LOCTEXT("FrameRateLimit", "Frame Rate Limit (0 = Unlimited)"), FrameRateSpinBox);

	PresetCombo = WidgetTree->ConstructWidget<UComboBoxString>();
	AddQualityOptions(PresetCombo);
	PresetCombo->AddOption(TEXT("Custom"));
	PresetCombo->OnSelectionChanged.AddUniqueDynamic(this, &UOptionsWidget::OnPresetChanged);
	AddRow(LOCTEXT("GraphicsPreset", "Graphics Preset"), PresetCombo);

	for (const FVideoQualitySetting& Setting : GetQualitySettings())
	{
		UComboBoxString* Combo = WidgetTree->ConstructWidget<UComboBoxString>();
		AddQualityOptions(Combo);
		Combo->OnSelectionChanged.AddUniqueDynamic(this, &UOptionsWidget::OnQualityChanged);

		QualityCombos.Add(Combo);
		AddRow(Setting.Label, Combo);
	}
}

void UOptionsWidget::RefreshVideoControls(UGameUserSettings* Settings)
{
	if (!Settings)
	{
		return;
	}

	TGuardValue<bool> RefreshGuard(bRefreshingControls, true);

	FIntPoint Resolution = Settings->GetScreenResolution();
	if (Resolution.X <= 0 || Resolution.Y <= 0)
	{
		Resolution = Settings->GetDesktopResolution();
	}

	if (Resolution.X <= 0 || Resolution.Y <= 0)
	{
		Resolution = FIntPoint(1280, 720);
	}

	int32 ResolutionIndex = Resolutions.IndexOfByKey(Resolution);
	if (ResolutionIndex == INDEX_NONE)
	{
		ResolutionIndex = Resolutions.Add(Resolution);
		ResolutionCombo->AddOption(FString::Printf(TEXT("%d x %d"), Resolution.X, Resolution.Y));
	}

	ResolutionCombo->SetSelectedIndex(ResolutionIndex);
	WindowModeCombo->SetSelectedIndex(static_cast<int32>(Settings->GetFullscreenMode()));
	VSyncCheckBox->SetIsChecked(Settings->IsVSyncEnabled());
	FrameRateSpinBox->SetValue(Settings->GetFrameRateLimit());

	const TArray<FVideoQualitySetting>& QualitySettings = GetQualitySettings();
	for (int32 Index = 0; Index < QualitySettings.Num(); ++Index)
	{
		const int32 Quality = (Settings->*QualitySettings[Index].GetValue)();
		QualityCombos[Index]->SetSelectedIndex(FMath::Clamp(Quality, 0, 4));
	}

	const int32 Preset = Settings->GetOverallScalabilityLevel();
	PresetCombo->SetSelectedIndex(Preset >= 0 ? FMath::Clamp(Preset, 0, 4) : 5);
}

void UOptionsWidget::OnPresetChanged(FString SelectedItem, ESelectInfo::Type SelectionType)
{
	if (bRefreshingControls)
	{
		return;
	}

	const int32 Preset = PresetCombo->GetSelectedIndex();
	if (Preset < 0 || Preset > 4)
	{
		return;
	}

	TGuardValue<bool> RefreshGuard(bRefreshingControls, true);
	for (UComboBoxString* Combo : QualityCombos)
	{
		Combo->SetSelectedIndex(Preset);
	}
}

void UOptionsWidget::OnQualityChanged(FString SelectedItem, ESelectInfo::Type SelectionType)
{
	if (bRefreshingControls || QualityCombos.IsEmpty())
	{
		return;
	}

	const int32 FirstQuality = QualityCombos[0]->GetSelectedIndex();
	int32 Preset = FirstQuality;

	for (UComboBoxString* Combo : QualityCombos)
	{
		if (Combo->GetSelectedIndex() != FirstQuality)
		{
			Preset = 5;
			break;
		}
	}

	TGuardValue<bool> RefreshGuard(bRefreshingControls, true);
	PresetCombo->SetSelectedIndex(Preset);
}

void UOptionsWidget::SaveVideoSettings()
{
	switch (SettingSwitcher->GetActiveWidgetIndex())
	{
	case 0:
		break;

	case 2:
		if (BindingsPanel && BindingsPanel->Save())
		{
			SetVisibility(ESlateVisibility::Collapsed);
		}
		return;

	default:
		// Audio settings are not implemented yet.
		return;
	}

	UGameUserSettings* Settings = UGameUserSettings::GetGameUserSettings();
	if (!Settings)
	{
		return;
	}

	const int32 ResolutionIndex = ResolutionCombo->GetSelectedIndex();
	if (!Resolutions.IsValidIndex(ResolutionIndex))
	{
		return;
	}

	const int32 WindowModeIndex = WindowModeCombo->GetSelectedIndex();
	if (WindowModeIndex < 0 || WindowModeIndex > 2)
	{
		return;
	}

	Settings->SetScreenResolution(Resolutions[ResolutionIndex]);
	Settings->SetFullscreenMode(static_cast<EWindowMode::Type>(WindowModeIndex));
	Settings->SetVSyncEnabled(VSyncCheckBox->IsChecked());
	Settings->SetFrameRateLimit(FrameRateSpinBox->GetValue());

	const TArray<FVideoQualitySetting>& QualitySettings = GetQualitySettings();
	for (int32 Index = 0; Index < QualitySettings.Num(); ++Index)
	{
		const int32 Quality = QualityCombos[Index]->GetSelectedIndex();
		(Settings->*QualitySettings[Index].SetValue)(FMath::Clamp(Quality, 0, 4));
	}

	Settings->ApplySettings(false);
	Settings->ConfirmVideoMode();
	Settings->SaveSettings();

	RefreshVideoControls(Settings);
	SetVisibility(ESlateVisibility::Collapsed);
}

void UOptionsWidget::DiscardVideoSettings()
{
	if (SettingSwitcher->GetActiveWidgetIndex() == 0)
	{
		RefreshVideoControls(UGameUserSettings::GetGameUserSettings());
	}
	else if (SettingSwitcher->GetActiveWidgetIndex() == 2 && BindingsPanel)
	{
		BindingsPanel->Refresh();
	}

	this->SetVisibility(ESlateVisibility::Collapsed);
}

void UOptionsWidget::RestoreVideoDefaults()
{
	switch (SettingSwitcher->GetActiveWidgetIndex())
	{
	case 0:
	{
		UGameUserSettings* Defaults = NewObject<UGameUserSettings>(this);
		Defaults->SetToDefaults();
		RefreshVideoControls(Defaults);
		return;
	}

	case 2:
		if (BindingsPanel)
		{
			BindingsPanel->Refresh(true);
		}
		return;

	default:
		// Audio settings are not implemented yet.
		return;
	}
}

void UOptionsWidget::ShowSettingsTab(int32 Index, const FText& Header)
{
	SettingSwitcher->SetActiveWidgetIndex(Index);
	CurrentTabHeader->SetText(Header);

	const bool bImplementedTab = Index == 0 || Index == 2;
	SaveButton->SetIsEnabled(bImplementedTab);
	DiscardButton->SetIsEnabled(bImplementedTab);
	DefaultButton->SetIsEnabled(bImplementedTab);
}

void UOptionsWidget::ShowVideoSettings()
{
	ShowSettingsTab(0, LOCTEXT("VideoSettingsHeader", "Video Settings"));
}

void UOptionsWidget::ShowAudioSettings()
{
	ShowSettingsTab(1, LOCTEXT("AudioSettingsHeader", "Audio Settings"));
}

void UOptionsWidget::ShowControlSettings()
{
	ShowSettingsTab(2, LOCTEXT("ControlSettingsHeader", "Bindings"));
}

#undef LOCTEXT_NAMESPACE