// Fill out your copyright notice in the Description page of Project Settings.
#include "Widgets/LevelStatsWidget.h"

#include "Components/TextBlock.h"
#include "Components/Button.h"
#include "Global/BaseGameInstance.h"

void ULevelStatsWidget::NativeConstruct()
{
	UBaseGameInstance* GameInstance = Cast<UBaseGameInstance>(GetGameInstance());
	if (GameInstance)
	{
		ContinueButton->OnClicked.AddDynamic(GameInstance, &UBaseGameInstance::ChangeLevel);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("You have the wrong game instance in the project settings"));
	}
}

void ULevelStatsWidget::SetupLevelStats()
{
	UBaseGameInstance* GameInstance = Cast<UBaseGameInstance>(GetGameInstance());
	if (GameInstance)
	{
		SetSpareParts(GameInstance->GetSparePartsGained());
		SetCurrentTime(GameInstance->GetLevelCurrentTime());

		FName CurrentLevelName = GameInstance->GetCurrentLevel();
		SetBestTime(GameInstance->GetLevelBestTime(CurrentLevelName));
		SetChallengeTime(GameInstance->GetLevelChallengeTime(CurrentLevelName));
		SetHasCompleted(GameInstance->IsLevelChallengeComplete(CurrentLevelName));
	}
}

void ULevelStatsWidget::SetSpareParts(int32 Count)
{
	SparePartsText->SetText(FText::AsNumber(Count));
}

void ULevelStatsWidget::SetCurrentTime(FTimespan Time)
{
	TimeCurrentText->SetText(FText::FromString(Time.ToString()));
}

void ULevelStatsWidget::SetBestTime(FTimespan Time)
{
	TimeBestText->SetText(FText::FromString(Time.ToString()));
}

void ULevelStatsWidget::SetChallengeTime(FTimespan Time)
{
	TimeChallengeText->SetText(FText::FromString(Time.ToString()));
}

void ULevelStatsWidget::SetHasCompleted(bool bHasCompleted)
{
	FText CompletedText = bHasCompleted ? FText::FromString(TEXT("Yes")) : FText::FromString(TEXT("No"));

	TimeCompletedText->SetText(CompletedText);
}