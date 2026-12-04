// Fill out your copyright notice in the Description page of Project Settings.
#include "Widgets/LevelStatsWidget.h"

#include "Components/TextBlock.h"
#include "Components/Button.h"
#include "Global/BaseGameInstance.h"

#include "Utility/BaseSaveGame.h"
#include "Components/Image.h"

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
		FName CurrentLevelName = GameInstance->GetCurrentLevel();
		const FLevelProgressionData& LevelData = GameInstance->GetLevelProgressionData(CurrentLevelName);

		if (LevelData.LevelTimeCurrent == FTimespan::Zero()) { return; }

		TimeCurrentText->SetText(FText::FromString(LevelData.LevelTimeCurrent.ToString(TEXT("%h:%m:%s"))));
		TimeBestText->SetText(FText::FromString(LevelData.LevelTimeBest.ToString(TEXT("%h:%m:%s"))));
		TimeChallengeText->SetText(FText::FromString(LevelData.LevelTimeToBeat.ToString(TEXT("%h:%m:%s"))));

		PartsCollectedText->SetText(FText::AsNumber(LevelData.SparePartsCollected));
		PartsBestText->SetText(FText::AsNumber(LevelData.PartsStatus.SparePartsBest));
		PartsUniqueText->SetText(FText::AsNumber(LevelData.PartsStatus.GetUniquePartsCollected()));

		// Update Challenge Images
		ChallengeLevelImage->SetVisibility(LevelData.ChallengeStatus[ChallengeType::LEVEL_COMPLETED] ? ESlateVisibility::Visible : ESlateVisibility::Hidden);
		ChallengePartsImage->SetVisibility(LevelData.ChallengeStatus[ChallengeType::LEVEL_PARTS_CHALLENGE] ? ESlateVisibility::Visible : ESlateVisibility::Hidden);
		ChallengeTimeImage->SetVisibility(LevelData.ChallengeStatus[ChallengeType::LEVEL_TIME_CHALLENGE] ? ESlateVisibility::Visible : ESlateVisibility::Hidden);
		ChallengeMasteryImage->SetVisibility(LevelData.ChallengeStatus[ChallengeType::LEVEL_MASTERY_CHALLENGE] ? ESlateVisibility::Visible : ESlateVisibility::Hidden);
	}
}