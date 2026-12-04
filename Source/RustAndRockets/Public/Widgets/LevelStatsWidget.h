// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "LevelStatsWidget.generated.h"

class UTextBlock;
class UButton;
class UImage;

UCLASS()
class RUSTANDROCKETS_API ULevelStatsWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	UFUNCTION(BlueprintCallable, Category = "LevelStats")
	void SetupLevelStats();

protected:
	UPROPERTY(VisibleAnywhere, meta = (BindWidgetOptional), Category = "LevelStats")
	TObjectPtr<UTextBlock> PartsCollectedText;

	UPROPERTY(VisibleAnywhere, meta = (BindWidgetOptional), Category = "LevelStats")
	TObjectPtr<UTextBlock> PartsBestText;

	UPROPERTY(VisibleAnywhere, meta = (BindWidgetOptional), Category = "LevelStats")
	TObjectPtr<UTextBlock> PartsUniqueText;


	UPROPERTY(VisibleAnywhere, meta = (BindWidgetOptional), Category = "LevelStats")
	TObjectPtr<UTextBlock> TimeCurrentText;

	UPROPERTY(VisibleAnywhere, meta = (BindWidgetOptional), Category = "LevelStats")
	TObjectPtr<UTextBlock> TimeBestText;

	UPROPERTY(VisibleAnywhere, meta = (BindWidgetOptional), Category = "LevelStats")
	TObjectPtr<UTextBlock> TimeChallengeText;

	UPROPERTY(VisibleAnywhere, meta = (BindWidgetOptional), Category = "LevelStats")
	TObjectPtr<UImage> ChallengeLevelImage;

	UPROPERTY(VisibleAnywhere, meta = (BindWidgetOptional), Category = "LevelStats")
	TObjectPtr<UImage> ChallengePartsImage;

	UPROPERTY(VisibleAnywhere, meta = (BindWidgetOptional), Category = "LevelStats")
	TObjectPtr<UImage> ChallengeTimeImage;

	UPROPERTY(VisibleAnywhere, meta = (BindWidgetOptional), Category = "LevelStats")
	TObjectPtr<UImage> ChallengeMasteryImage;

	UPROPERTY(VisibleAnywhere, meta = (BindWidgetOptional), Category = "LevelStats")
	TObjectPtr<UButton> ContinueButton;

protected:
	virtual void NativeConstruct() override;
};
