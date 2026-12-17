// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "PlayerHUD.generated.h"

class UImage;
class UResourceFrameWidget;
class ULevelStatsWidget;
class UTextBlock;
class UHorizontalBox;
/**
 * 
 */
UCLASS()
class RUSTANDROCKETS_API UPlayerHUD : public UUserWidget
{
	GENERATED_BODY()
	
public:
	UFUNCTION(BlueprintCallable, Category = "HUD|Targeting")
	void SetTargetActor(AActor* TargetActor);

	UFUNCTION(BlueprintCallable, Category = "HUD|Targeting")
	FVector GetAimDestination();

	UFUNCTION(BlueprintCallable, Category = "HUD|Resources")
	void SetFuelBarPercent(float Percent);

	UFUNCTION(BlueprintCallable, Category = "HUD|Resources")
	void SetAirChargeCount(int32 Count);

	UFUNCTION(BlueprintCallable, Category = "HUD|Resources")
	void SetHealthBar(int32 Count);

	UFUNCTION(BlueprintCallable, Category = "HUD|Resources")
	void SetLevelMode(bool bIsOverworld, int32 PartsMinor = 0, int32 PartsMajor = 0);

	UFUNCTION(BlueprintCallable, Category = "HUD|Interact")
	void SetInteractText(const FText& Text, FKey Key);

	UFUNCTION(BlueprintCallable, Category = "HUD|LevelStats")
	void ShowStatsFrame();

	UFUNCTION(BlueprintCallable, Category = "HUD|Collection")
	void SetPartsOverworld(int32 SpareParts, int32 GoldenParts);

	UFUNCTION(BlueprintCallable, Category = "HUD|Collection")
	void SetPartsCurrent(int32 SpareParts, int32 SparePartsBest, int32 SparePartsNew);

protected:
	UPROPERTY(VisibleAnywhere, meta = (BindWidget), Category = "HUD|Resources")
	TObjectPtr<UResourceFrameWidget> ResourceFrame;

	UPROPERTY(VisibleAnywhere, meta = (BindWidget), Category = "HUD|LevelStats")
	TObjectPtr<ULevelStatsWidget> LevelStatsFrame;

	UPROPERTY(VisibleAnywhere, meta = (BindWidgetOptional), Category = "HUD|Interact")
	TObjectPtr<UTextBlock> PartsValueMinor; //Used for current spare parts in level and total spare parts in overworld

	UPROPERTY(VisibleAnywhere, meta = (BindWidgetOptional), Category = "HUD|Interact")
	TObjectPtr<UTextBlock> PartsValueMajor; //Used for best spare parts in level and golden spare parts in overworld

	UPROPERTY(VisibleAnywhere, meta = (BindWidgetOptional), Category = "HUD|Interact")
	TObjectPtr<UTextBlock> PartsValueUnique; //Used to display new spare parts collected in level

	UPROPERTY(VisibleAnywhere, meta = (BindWidgetOptional), Category = "HUD|Targeting")
	TObjectPtr<UImage> TargetIndicator;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "HUD|Targeting")
	FVector TargetIndicatorOffset = FVector(0.0f, 0.0f, 0.0f);

	UPROPERTY(VisibleAnywhere, meta = (BindWidgetOptional), Category = "HUD|Targeting")
	TObjectPtr<UImage> CrossHair;

	UPROPERTY(VisibleAnywhere, Category = "HUD|Targeting")
	FVector EndPoint;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "HUD|Targeting")
	float EndPointDistance = 1500.0f;

	UPROPERTY(VisibleAnywhere, meta = (BindWidgetOptional), Category = "HUD|Interact")
	TObjectPtr<UHorizontalBox> InteractContainer;

	UPROPERTY(VisibleAnywhere, meta = (BindWidgetOptional), Category = "HUD|Interact")
	TObjectPtr<UTextBlock> InteractText;

	UPROPERTY(VisibleAnywhere, meta = (BindWidgetOptional), Category = "HUD|Interact")
	TObjectPtr<UImage> InteractKeyImage;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "HUD|KeyBinds")
	TMap<FKey, TObjectPtr<UTexture>> KeyTextures;

protected:
	virtual void NativeConstruct() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

private:
	TObjectPtr<AActor> PlayerActor;

	UPROPERTY()
	TWeakObjectPtr<AActor> IndicatorTarget;

	TArray<AActor*> ActorsToIgnore;
	FCollisionObjectQueryParams ObjectQueryParams;

private:
	void UpdateTargetIndicator();
	void UpdateCrossHair();
};
