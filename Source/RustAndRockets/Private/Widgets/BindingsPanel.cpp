#include "Widgets/BindingsPanel.h"
#include "UserSettings/CameraUserSettings.h"

#include "Blueprint/UserWidget.h"
#include "Blueprint/WidgetTree.h"
#include "Components/CheckBox.h"
#include "Components/HorizontalBox.h"
#include "Components/HorizontalBoxSlot.h"
#include "Components/Image.h"
#include "Components/InputKeySelector.h"
#include "Components/ScrollBox.h"
#include "Components/ScrollBoxSlot.h"
#include "Components/SizeBox.h"
#include "Components/Slider.h"
#include "Components/TextBlock.h"
#include "Components/VerticalBox.h"
#include "Components/VerticalBoxSlot.h"
#include "Engine/LocalPlayer.h"
#include "Engine/Texture2D.h"
#include "EnhancedInputSubsystems.h"
#include "InputMappingContext.h"
#include <Components/Spacer.h>

#define LOCTEXT_NAMESPACE "BindingsPanel"

namespace
{
    bool IsAxisKey(const FKey& Key)
    {
        return Key.IsAxis1D() || Key.IsAxis2D() || Key.IsAxis3D();
    }
}

UEnhancedInputUserSettings* UBindingsPanel::GetInputSettings() const
{
    UUserWidget* Owner = OwnerWidget.Get();
    ULocalPlayer* LocalPlayer = Owner ? Owner->GetOwningLocalPlayer() : nullptr;
    if (!LocalPlayer)
    {
        return nullptr;
    }

    UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(LocalPlayer);

    return Subsystem ? Subsystem->GetUserSettings() : nullptr;
}

void UBindingsPanel::Initialize(UUserWidget* InOwner, UScrollBox* InScrollBox,
    const TArray<TObjectPtr<UInputMappingContext>>& MappingContexts, const TMap<FKey, TObjectPtr<UTexture>>& InKeyTextures)
{
    OwnerWidget = InOwner;
    ScrollBox = InScrollBox;
    KeyTextures = InKeyTextures;

    if (UEnhancedInputUserSettings* Settings = GetInputSettings())
    {
        for (UInputMappingContext* Context : MappingContexts)
        {
            if (Context)
            {
                Settings->RegisterInputMappingContext(Context);
            }
        }
    }

    Refresh();
}

void UBindingsPanel::Refresh(bool bUseDefaults)
{
    UUserWidget* Owner = OwnerWidget.Get();
    if (!Owner || !Owner->WidgetTree || !ScrollBox)
    {
        return;
    }

    ScrollBox->ClearChildren();
    Entries.Reset();
    ProfileId.Reset();

    UWidgetTree* Tree = Owner->WidgetTree;

    const auto MakeLabel = [Tree](const FText& Text, float FontSize = 16)
    {
        UTextBlock* Label = Tree->ConstructWidget<UTextBlock>();
        Label->SetText(Text);
        Label->SetAutoWrapText(true);

        FSlateFontInfo Font = Label->GetFont();
        Font.Size = FontSize;
        Label->SetFont(Font);

        return Label;
    };

    const auto AddCell = [](UHorizontalBox* Row, UWidget* Widget)
    {
        UHorizontalBoxSlot* Slot = Row->AddChildToHorizontalBox(Widget);
        Slot->SetSize(FSlateChildSize(ESlateSizeRule::Fill));
        Slot->SetVerticalAlignment(VAlign_Center);
        Slot->SetPadding(FMargin(8.0f, 4.0f));
    };

    const auto AddRow = [this](UHorizontalBox* Row)
    {
        UScrollBoxSlot* Slot = CastChecked<UScrollBoxSlot>(ScrollBox->AddChild(Row));
        Slot->SetPadding(FMargin(8.0f, 4.0f));
    };

    //StatusText = MakeLabel(LOCTEXT("BindingHelp", "Click a binding to change it"));
	ScrollBox->AddChild(MakeLabel(LOCTEXT("CameraSettings", "Camera Settings"), 24));

    const UCameraUserSettings* CameraSettings = UCameraUserSettings::Get();
    const float Sensitivity = bUseDefaults ? 1.0f : FMath::Clamp(CameraSettings->CameraSensitivity, 0.1f, 3.0f);

    UHorizontalBox* SensitivityRow = Tree->ConstructWidget<UHorizontalBox>();
    AddCell(SensitivityRow, MakeLabel(LOCTEXT("CameraSensitivity", "Camera Sensitivity")));

    UHorizontalBox* SensitivityControl = Tree->ConstructWidget<UHorizontalBox>();

    CameraSensitivitySlider = Tree->ConstructWidget<USlider>();
    CameraSensitivitySlider->SetMinValue(0.1f);
    CameraSensitivitySlider->SetMaxValue(3.0f);
    CameraSensitivitySlider->SetStepSize(0.05f);
    CameraSensitivitySlider->SetValue(Sensitivity);
    CameraSensitivitySlider->OnValueChanged.AddUniqueDynamic(this, &UBindingsPanel::OnCameraSensitivityChanged);

    UHorizontalBoxSlot* SliderSlot = SensitivityControl->AddChildToHorizontalBox(CameraSensitivitySlider);
    SliderSlot->SetSize(FSlateChildSize(ESlateSizeRule::Fill));
    SliderSlot->SetVerticalAlignment(VAlign_Center);

    CameraSensitivityValue = MakeLabel(FText::GetEmpty());

    UHorizontalBoxSlot* ValueSlot = SensitivityControl->AddChildToHorizontalBox(CameraSensitivityValue);
    ValueSlot->SetVerticalAlignment(VAlign_Center);
    ValueSlot->SetPadding(FMargin(16.0f, 0.0f, 0.0f, 0.0f));

    OnCameraSensitivityChanged(Sensitivity);
    AddCell(SensitivityRow, SensitivityControl);
    AddRow(SensitivityRow);

    UHorizontalBox* InvertRow = Tree->ConstructWidget<UHorizontalBox>();
    AddCell(InvertRow, MakeLabel(LOCTEXT("InvertCameraY", "Invert Camera Y")));

    InvertCameraCheckBox = Tree->ConstructWidget<UCheckBox>();
    InvertCameraCheckBox->SetIsChecked(!bUseDefaults && CameraSettings->bInvertCameraY);
    AddCell(InvertRow, InvertCameraCheckBox);
    AddRow(InvertRow);

	USpacer* Spacer = Tree->ConstructWidget<USpacer>();
    Spacer->SetSize(FVector2D(0.0f, 16.0f));
    ScrollBox->AddChild(Spacer);

    ScrollBox->AddChild(MakeLabel(LOCTEXT("BindingLabel", "Control Bindings"), 24));

    UHorizontalBox* BindLabelRow = Tree->ConstructWidget<UHorizontalBox>();
    StatusText = MakeLabel(LOCTEXT("BindingHelp", "Click a binding to change it"));
    AddCell(BindLabelRow, StatusText);
    AddRow(BindLabelRow);

    UEnhancedInputUserSettings* Settings = GetInputSettings();
    UEnhancedPlayerMappableKeyProfile* Profile = Settings ? Settings->GetActiveKeyProfile() : nullptr;

    if (!Profile)
    {
        StatusText->SetText(LOCTEXT("MissingSettings", "Input settings are unavailable. Enable Enhanced Input User Settings."));
        return;
    }

    ProfileId = Profile->GetProfileIdString();

    UHorizontalBox* Header = Tree->ConstructWidget<UHorizontalBox>();
    AddCell(Header, MakeLabel(LOCTEXT("ActionColumn", "Action")));
    AddCell(Header, MakeLabel(LOCTEXT("KeyboardColumn", "Mouse & Keyboard")));
    AddCell(Header, MakeLabel(LOCTEXT("ControllerColumn", "Controller")));
    AddRow(Header);

    struct FGroupedBindingRow
    {
        FText DisplayName;
        TArray<const FPlayerKeyMapping*> Mappings;
    };

    const TMap<FName, FKeyMappingRow>& Rows = Profile->GetPlayerMappingRows();
    TMap<FString, FGroupedBindingRow> GroupedRows;

    const auto GetActionName = [&Rows](FName MappingName)
    {
        FString Name = MappingName.ToString();

        if (Name.EndsWith(TEXT("MKB"), ESearchCase::CaseSensitive))
        {
            Name.LeftChopInline(3);
            Name.RemoveFromEnd(TEXT("_"));
            return Name;
        }

        if (Name.EndsWith(TEXT("C"), ESearchCase::CaseSensitive))
        {
            FString BaseName = Name.LeftChop(1);
            BaseName.RemoveFromEnd(TEXT("_"));

            const FName KeyboardName(*(BaseName + TEXT("MKB")));
            const FName KeyboardNameWithSeparator(*(BaseName + TEXT("_MKB")));

            // Only strip C when a matching keyboard mapping exists.
            if (Rows.Contains(KeyboardName) || Rows.Contains(KeyboardNameWithSeparator))
            {
                return BaseName;
            }
        }

        return Name;
    };

    for (const TPair<FName, FKeyMappingRow>& Pair : Rows)
    {
        for (const FPlayerKeyMapping& Mapping : Pair.Value.Mappings)
        {
            const FKey Key = bUseDefaults ? Mapping.GetDefaultKey() : Mapping.GetCurrentKey();

            if (IsAxisKey(Mapping.GetDefaultKey()) || IsAxisKey(Key))
            {
                continue;
            }

            const FString ActionName = GetActionName(Pair.Key);
            FGroupedBindingRow& Group = GroupedRows.FindOrAdd(ActionName);

            if (Group.DisplayName.IsEmpty())
            {
                Group.DisplayName = Mapping.GetDisplayName().IsEmpty() ? FText::FromString(ActionName) : Mapping.GetDisplayName();
            }

            Group.Mappings.Add(&Mapping);
        }
    }

    TArray<FString> ActionNames;
    GroupedRows.GetKeys(ActionNames);
    ActionNames.Sort();

    for (const FString& ActionName : ActionNames)
    {
        FGroupedBindingRow& Group = GroupedRows.FindChecked(ActionName);

        Group.Mappings.Sort([](const FPlayerKeyMapping& A, const FPlayerKeyMapping& B)
        {
            if (A.GetMappingName() != B.GetMappingName())
            {
                return A.GetMappingName().ToString() < B.GetMappingName().ToString();
            }

            return static_cast<uint8>(A.GetSlot()) < static_cast<uint8>(B.GetSlot());
        });

        UHorizontalBox* Row = Tree->ConstructWidget<UHorizontalBox>();
        UVerticalBox* KeyboardColumn = Tree->ConstructWidget<UVerticalBox>();
        UVerticalBox* ControllerColumn = Tree->ConstructWidget<UVerticalBox>();

        AddCell(Row, MakeLabel(Group.DisplayName));
        AddCell(Row, KeyboardColumn);
        AddCell(Row, ControllerColumn);

        for (const FPlayerKeyMapping* Mapping : Group.Mappings)
        {
            const FKey& DefaultKey = Mapping->GetDefaultKey();
            const FKey Key = bUseDefaults ? DefaultKey : Mapping->GetCurrentKey();

            const bool bGamepad = DefaultKey.IsValid() ? DefaultKey.IsGamepadKey() : Key.IsGamepadKey();

            UVerticalBox* Column = bGamepad ? ControllerColumn : KeyboardColumn;
            UHorizontalBox* BindingControl = Tree->ConstructWidget<UHorizontalBox>();

            UImage* KeyImage = Tree->ConstructWidget<UImage>();
            KeyImage->SetVisibility(ESlateVisibility::Collapsed);

            USizeBox* IconBox = Tree->ConstructWidget<USizeBox>();
            IconBox->SetWidthOverride(40.0f);
            IconBox->SetHeightOverride(40.0f);
            IconBox->AddChild(KeyImage);

            UHorizontalBoxSlot* IconSlot = BindingControl->AddChildToHorizontalBox(IconBox);
            IconSlot->SetVerticalAlignment(VAlign_Center);
            IconSlot->SetPadding(FMargin(0.0f, 0.0f, 8.0f, 0.0f));

            UInputKeySelector* Selector = Tree->ConstructWidget<UInputKeySelector>();
            Selector->SetAllowModifierKeys(false);
            Selector->SetAllowGamepadKeys(bGamepad);
            Selector->SetSelectedKey(FInputChord(Key));
            Selector->SetKeySelectionText(LOCTEXT("PressToBind", "Press to Bind"));
            Selector->SetNoKeySpecifiedText(LOCTEXT("Unbound", "Unbound"));
            Selector->SetEscapeKeys(TArray<FKey>{ EKeys::BackSpace });

            FSlateFontInfo SelectorFont = StatusText->GetFont();
            SelectorFont.Size = 16;
            Selector->SetTextStyle(FTextBlockStyle()
                .SetFont(SelectorFont)
				.SetColorAndOpacity(FSlateColor(FLinearColor::White)));

            Selector->SetToolTipText(bGamepad
                ? LOCTEXT("CaptureController", "Click, then press a controller button. Backspace cancels.")
                : LOCTEXT("CaptureKeyboard", "Click, then press a keyboard or mouse button. Backspace cancels."));

            Selector->OnKeySelected.AddUniqueDynamic(this, &UBindingsPanel::OnBindingKeySelected);

            UHorizontalBoxSlot* SelectorSlot = BindingControl->AddChildToHorizontalBox(Selector);
            SelectorSlot->SetSize(FSlateChildSize(ESlateSizeRule::Fill));
            SelectorSlot->SetVerticalAlignment(VAlign_Center);

            UVerticalBoxSlot* BindingSlot = Column->AddChildToVerticalBox(BindingControl);
            BindingSlot->SetPadding(FMargin(0.0f, 2.0f));

            FBindingPanelEntry Entry;
            Entry.MappingName = Mapping->GetMappingName();
            Entry.Slot = Mapping->GetSlot();
            Entry.HardwareDeviceId = Mapping->GetHardwareDeviceId().HardwareDeviceIdentifier;
            Entry.OriginalKey = Mapping->GetCurrentKey();
            Entry.bGamepad = bGamepad;
            Entry.Selector = Selector;
            Entry.KeyImage = KeyImage;
            Entries.Add(Entry);
        }

        for (UVerticalBox* Column : { KeyboardColumn, ControllerColumn })
        {
            if (Column->GetChildrenCount() == 0)
            {
                Column->AddChildToVerticalBox(MakeLabel(LOCTEXT("NoBinding", "-")));
            }
        }

        AddRow(Row);
    }

    UpdateKeyImages();

    if (Entries.IsEmpty())
    {
        StatusText->SetText(LOCTEXT("NoMappings", "No player-mappable button inputs found. Configure and register your Input Mapping Context."));
    }
}

void UBindingsPanel::UpdateKeyImages()
{
    for (const FBindingPanelEntry& Entry : Entries)
    {
        if (!Entry.Selector || !Entry.KeyImage)
        {
            continue;
        }

        const FKey Key = Entry.Selector->GetSelectedKey().Key;
        const TObjectPtr<UTexture>* Texture = KeyTextures.Find(Key);

        UTexture2D* Texture2D = Texture ? Cast<UTexture2D>(Texture->Get()) : nullptr;

        Entry.KeyImage->SetBrushFromTexture(Texture2D);
        Entry.KeyImage->SetVisibility(Texture2D ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Collapsed);
    }
}

void UBindingsPanel::OnBindingKeySelected(FInputChord SelectedKey)
{
    UpdateKeyImages();
}

void UBindingsPanel::OnCameraSensitivityChanged(float Value)
{
    if (CameraSensitivityValue)
    {
        CameraSensitivityValue->SetText(FText::FromString(FString::Printf(TEXT("%.2fx"), Value)));
    }
}

bool UBindingsPanel::Save()
{
    UEnhancedInputUserSettings* Settings = GetInputSettings();
    if (!Settings || Settings->GetActiveKeyProfileId() != ProfileId)
    {
        if (StatusText)
        {
            StatusText->SetText(LOCTEXT("ProfileChanged", "The input profile changed. Discard changes and try again."));
        }
        return false;
    }

    TArray<FMapPlayerKeyArgs> Changes;
    TArray<FMapPlayerKeyArgs> Rollback;

    for (const FBindingPanelEntry& Entry : Entries)
    {
        if (Entry.Selector->GetIsSelectingKey())
        {
            StatusText->SetText(LOCTEXT("CaptureInProgress", "Finish selecting a key before saving."));
            return false;
        }

        const FInputChord Chord = Entry.Selector->GetSelectedKey();
        const FKey Key = Chord.Key;

        // Preserve already-unbound entries, but do not allow clearing a
        // valid binding through this panel.
        if (Key == Entry.OriginalKey)
        {
            continue;
        }

        if (!Key.IsValid() || IsAxisKey(Key) || Key.IsGamepadKey() != Entry.bGamepad || Chord.bShift || Chord.bCtrl || Chord.bAlt || Chord.bCmd)
        {
            StatusText->SetText(LOCTEXT("InvalidDevice", "Use a keyboard/mouse button in the keyboard column, or a controller button in the controller column."));
            return false;
        }

        FMapPlayerKeyArgs Args;
        Args.MappingName = Entry.MappingName;
        Args.Slot = Entry.Slot;
        Args.HardwareDeviceId = Entry.HardwareDeviceId;
        Args.ProfileIdString = ProfileId;
        Args.NewKey = Key;
        Args.bCreateMatchingSlotIfNeeded = false;
        Args.bDeferOnSettingsChangedBroadcast = true;
        Changes.Add(Args);

        Args.NewKey = Entry.OriginalKey;
        Rollback.Add(Args);
    }

    for (int32 Index = 0; Index < Changes.Num(); ++Index)
    {
        FGameplayTagContainer FailureReasons;
        Settings->MapPlayerKey(Changes[Index], FailureReasons);

        if (!FailureReasons.IsEmpty())
        {
            for (int32 RestoreIndex = 0; RestoreIndex <= Index; ++RestoreIndex)
            {
                FGameplayTagContainer RestoreFailures;
                Settings->MapPlayerKey(Rollback[RestoreIndex], RestoreFailures);
            }

            StatusText->SetText(LOCTEXT("MappingFailed", "Unable to save bindings. Check the player-mappable mapping names and slots."));
            return false;
        }
    }

    Settings->ApplySettings();

    if (UUserWidget* Owner = OwnerWidget.Get())
    {
        if (ULocalPlayer* LocalPlayer = Owner->GetOwningLocalPlayer())
        {
            UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(LocalPlayer);
            if (Subsystem)
            {
                Subsystem->RequestRebuildControlMappings(FModifyContextOptions(), EInputMappingRebuildType::RebuildWithFlush);
            }
        }
    }

    Settings->SaveSettings();

    if (CameraSensitivitySlider && InvertCameraCheckBox)
    {
        UCameraUserSettings::Save(CameraSensitivitySlider->GetValue(), InvertCameraCheckBox->IsChecked());
    }

    Refresh();
    return true;
}

#undef LOCTEXT_NAMESPACE