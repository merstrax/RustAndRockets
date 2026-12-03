// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ResourceFrameWidget.generated.h"

class UProgressBar;
class UImage;
class UTextBlock;
/**
 * 
 */
UCLASS()
class RUSTANDROCKETS_API UResourceFrameWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	UFUNCTION(BlueprintCallable)
	void SetFuelBarPercent(float Percent);

	UFUNCTION(BlueprintCallable)
	void SetAirChargeCount(int32 Count);

	UFUNCTION(BlueprintCallable)
	void SetHealthBar(int32 Count);

	UFUNCTION(BlueprintCallable)
	void SetDisabledTextVisibility(bool bIsVisible);

protected:
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	TObjectPtr<UImage> HealthBarImage_1;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	TObjectPtr<UImage> HealthBarImage_2;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	TObjectPtr<UImage> HealthBarImage_3;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	TObjectPtr<UImage> HealthBarImage_4;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	TObjectPtr<UImage> HealthBarImage_5;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	TObjectPtr<UImage> HealthBarImage_6;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	TObjectPtr<UProgressBar> FuelBar;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	TObjectPtr<UImage> AirChargeImage_1;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	TObjectPtr<UImage> AirChargeImage_2;

	UPROPERTY(VisibleAnywhere, meta = (BindWidgetOptional), Category = "LevelStats")
	TObjectPtr<UTextBlock> DisabledText;

protected:
	virtual void NativeConstruct() override;

private:
	TArray<TObjectPtr<UImage>> HealthBarImages;
};
