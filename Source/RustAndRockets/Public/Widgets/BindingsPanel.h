#pragma once

#include "CoreMinimal.h"
#include "UserSettings/EnhancedInputUserSettings.h"
#include "BindingsPanel.generated.h"

class UCheckBox;
class UImage;
class UInputKeySelector;
class UInputMappingContext;
class UScrollBox;
class USlider;
class UTextBlock;
class UTexture;
class UUserWidget;

USTRUCT()
struct FBindingPanelEntry
{
    GENERATED_BODY()

    UPROPERTY()
    FName MappingName;

    UPROPERTY()
    EPlayerMappableKeySlot Slot = EPlayerMappableKeySlot::First;

    UPROPERTY()
    FName HardwareDeviceId;

    UPROPERTY()
    FKey OriginalKey;

    UPROPERTY()
    bool bGamepad = false;

    UPROPERTY()
    TObjectPtr<UInputKeySelector> Selector;

    UPROPERTY()
    TObjectPtr<UImage> KeyImage;
};

UCLASS()
class RUSTANDROCKETS_API UBindingsPanel : public UObject
{
    GENERATED_BODY()

public:
    void Initialize(UUserWidget* InOwner, UScrollBox* InScrollBox, 
        const TArray<TObjectPtr<UInputMappingContext>>& MappingContexts, 
        const TMap<FKey, TObjectPtr<UTexture>>& InKeyTextures);

    void Refresh(bool bUseDefaults = false);
    bool Save();

private:
    UPROPERTY(Transient)
    TWeakObjectPtr<UUserWidget> OwnerWidget;

    UPROPERTY(Transient)
    TObjectPtr<UScrollBox> ScrollBox;

    UPROPERTY(Transient)
    TObjectPtr<UTextBlock> StatusText;

    UPROPERTY(Transient)
    TArray<FBindingPanelEntry> Entries;

    UPROPERTY(Transient)
    TMap<FKey, TObjectPtr<UTexture>> KeyTextures;

    UPROPERTY(Transient)
    TObjectPtr<USlider> CameraSensitivitySlider;

    UPROPERTY(Transient)
    TObjectPtr<UTextBlock> CameraSensitivityValue;

    UPROPERTY(Transient)
    TObjectPtr<UCheckBox> InvertCameraCheckBox;

    FString ProfileId;

private:
    UEnhancedInputUserSettings* GetInputSettings() const;

    void UpdateKeyImages();

    UFUNCTION()
    void OnBindingKeySelected(FInputChord SelectedKey);

    UFUNCTION()
    void OnCameraSensitivityChanged(float Value);
};