// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "LevelStatsWidget.generated.h"

class UTextBlock;
class UButton;

UCLASS()
class RUSTANDROCKETS_API ULevelStatsWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	UFUNCTION(BlueprintCallable, Category = "LevelStats")
	void SetupLevelStats();

protected:
	UPROPERTY(VisibleAnywhere, meta = (BindWidgetOptional), Category = "LevelStats")
	TObjectPtr<UTextBlock> SparePartsText;

	UPROPERTY(VisibleAnywhere, meta = (BindWidgetOptional), Category = "LevelStats")
	TObjectPtr<UTextBlock> TimeCurrentText;

	UPROPERTY(VisibleAnywhere, meta = (BindWidgetOptional), Category = "LevelStats")
	TObjectPtr<UTextBlock> TimeBestText;

	UPROPERTY(VisibleAnywhere, meta = (BindWidgetOptional), Category = "LevelStats")
	TObjectPtr<UTextBlock> TimeChallengeText;

	UPROPERTY(VisibleAnywhere, meta = (BindWidgetOptional), Category = "LevelStats")
	TObjectPtr<UTextBlock> TimeCompletedText;

	UPROPERTY(VisibleAnywhere, meta = (BindWidgetOptional), Category = "LevelStats")
	TObjectPtr<UButton> ContinueButton;

protected:
	virtual void NativeConstruct() override;

	UFUNCTION(BlueprintCallable, Category = "LevelStats")
	void SetSpareParts(int32 Count);

	UFUNCTION(BlueprintCallable, Category = "LevelStats")
	void SetCurrentTime(FTimespan Time);

	UFUNCTION(BlueprintCallable, Category = "LevelStats")
	void SetBestTime(FTimespan Time);

	UFUNCTION(BlueprintCallable, Category = "LevelStats")
	void SetChallengeTime(FTimespan Time);

	UFUNCTION(BlueprintCallable, Category = "LevelStats")
	void SetHasCompleted(bool bHasCompleted);
};
