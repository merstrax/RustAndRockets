// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "OptionsWidget.generated.h"

class UButton;
class UCheckBox;
class UComboBoxString;
class UScrollBox;
class USpinBox;
class UTextBlock;
class UWidgetSwitcher;
class UGameUserSettings;
class UBindingsPanel;
class UInputMappingContext;

UCLASS()
class RUSTANDROCKETS_API UOptionsWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UScrollBox> VideoScrollBox;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> SaveButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> DiscardButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> DefaultButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> VideoSettingsButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> AudioSettingsButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> ControlSettingsButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UWidgetSwitcher> SettingSwitcher;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> CurrentTabHeader;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UScrollBox> ControlScrollBox;

	UPROPERTY(EditDefaultsOnly, Category = "Options|Bindings")
	TArray<TObjectPtr<UInputMappingContext>> BindingsMappingContexts;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "HUD|KeyBinds")
	TMap<FKey, TObjectPtr<UTexture>> KeyTextures;

protected:
	virtual void NativeConstruct() override;

private:
	UPROPERTY(Transient)
	TObjectPtr<UComboBoxString> ResolutionCombo;

	UPROPERTY(Transient)
	TObjectPtr<UComboBoxString> WindowModeCombo;

	UPROPERTY(Transient)
	TObjectPtr<UComboBoxString> PresetCombo;

	UPROPERTY(Transient)
	TObjectPtr<UCheckBox> VSyncCheckBox;

	UPROPERTY(Transient)
	TObjectPtr<USpinBox> FrameRateSpinBox;

	UPROPERTY(Transient)
	TArray<TObjectPtr<UComboBoxString>> QualityCombos;

	TArray<FIntPoint> Resolutions;
	bool bRefreshingControls = false;

	UPROPERTY(Transient)
	TObjectPtr<UBindingsPanel> BindingsPanel;

private:
	void BuildVideoControls();
	void RefreshVideoControls(UGameUserSettings* Settings);
	void ShowSettingsTab(int32 Index, const FText& Header);

	UFUNCTION()
	void SaveVideoSettings();

	UFUNCTION()
	void DiscardVideoSettings();

	UFUNCTION()
	void RestoreVideoDefaults();

	UFUNCTION()
	void ShowVideoSettings();

	UFUNCTION()
	void ShowAudioSettings();

	UFUNCTION()
	void ShowControlSettings();

	UFUNCTION()
	void OnPresetChanged(FString SelectedItem, ESelectInfo::Type SelectionType);

	UFUNCTION()
	void OnQualityChanged(FString SelectedItem, ESelectInfo::Type SelectionType);
};
