// Fill out your copyright notice in the Description page of Project Settings.
#include "Global/BaseGameInstance.h"

#include "Misc/DateTime.h"
#include "Kismet/GameplayStatics.h"

//--------------------------------------------------------------//
// Game Level Functions
//--------------------------------------------------------------//
void UBaseGameInstance::LoadFirstLevel()
{
	if (HasGameSave())
	{
		LoadGame();

		bool bHasBeatFirstLevel = IsLevelChallengeClaimed(FirstMapName, ChallengeType::LEVEL_COMPLETED);
		if (bHasBeatFirstLevel) 
		{
			LoadLevelSafe(WorldMapName);
			return;
		}
	}
	else
	{
		NewGame();
	}

	LoadLevelSafe(FirstMapName);
}

void UBaseGameInstance::QuitTheGame()
{
	SaveGame();

	UWorld* World = GEngine->GetWorldFromContextObject(this, EGetWorldErrorMode::LogAndReturnNull);
	if (World == nullptr)
	{
		return;
	}

	APlayerController* PlayerController = World->GetFirstPlayerController();
	if (PlayerController)
	{
		PlayerController->ConsoleCommand("quit");
	}
}

void UBaseGameInstance::LoadCurrentLevel()
{
	LoadLevelSafe(LevelIndex);
}

void UBaseGameInstance::QuitToMenu()
{
	SaveGame();
	LoadLevelSafe("MainMenuMap");
}

void UBaseGameInstance::LoadLevelSafe(int Index)
{
	UWorld* World = GEngine->GetWorldFromContextObject(this, EGetWorldErrorMode::LogAndReturnNull);
	if (World == nullptr)
	{
		return;
	}

	if (Index >= 0 && Index < Levels.Num())
	{
		LevelIndex = Index;
		FString Cmd = Levels[Index].ToString();
		GEngine->SetClientTravel(World, *Cmd, ETravelType::TRAVEL_Absolute);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("Invalid level index: %d"), Index);
	}
}

void UBaseGameInstance::LoadLevelSafe(FName LevelName)
{
	UWorld* World = GEngine->GetWorldFromContextObject(this, EGetWorldErrorMode::LogAndReturnNull);
	if (World == nullptr)
	{
		return;
	}

	if (Levels.Contains(LevelName))
	{
		LevelIndex = Levels.IndexOfByKey(LevelName);
		FString Cmd = LevelName.ToString();
		GEngine->SetClientTravel(World, *Cmd, ETravelType::TRAVEL_Absolute);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("Invalid level name: %s"), *LevelName.ToString());
	}
}

void UBaseGameInstance::NewGame(const FString& SlotName, int32 InUserIndex)
{
	SpareParts = 0;
	GoldParts = 0;
	LevelTimesBest.Empty();
	LevelPartsBest.Empty();
	LevelPartsClaimed.Empty();
	LevelChallengeClaimed.Empty();
}

void UBaseGameInstance::SaveGame(const FString& SlotName, int32 InUserIndex) const
{
	UBaseSaveGame* SaveGameInstance = Cast<UBaseSaveGame>(UGameplayStatics::CreateSaveGameObject(UBaseSaveGame::StaticClass()));
	if(!SaveGameInstance)
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to create SaveGameInstance."));
		return;
	}

	SaveGameInstance->SpareParts = SpareParts;
	SaveGameInstance->GoldParts = GoldParts;
	SaveGameInstance->LevelTimesBest = LevelTimesBest;
	SaveGameInstance->LevelPartsBest = LevelPartsBest;
	SaveGameInstance->LevelPartsClaimed = LevelPartsClaimed;
	SaveGameInstance->LevelChallengeClaimed = LevelChallengeClaimed;

	UGameplayStatics::SaveGameToSlot(SaveGameInstance, SlotName, InUserIndex);
}

bool UBaseGameInstance::LoadGame(const FString& SlotName, int32 InUserIndex)
{
	if (!HasGameSave(SlotName, InUserIndex))
	{
		return false;
	}

	UBaseSaveGame* LoadGameInstance = Cast<UBaseSaveGame>(UGameplayStatics::LoadGameFromSlot(SlotName, InUserIndex));
	if(!LoadGameInstance)
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to load LoadGameInstance."));
		return false;
	}

	SpareParts = LoadGameInstance->SpareParts;
	GoldParts = LoadGameInstance->GoldParts;
	LevelTimesBest = LoadGameInstance->LevelTimesBest;
	LevelPartsBest = LoadGameInstance->LevelPartsBest;
	LevelPartsClaimed = LoadGameInstance->LevelPartsClaimed;
	LevelChallengeClaimed = LoadGameInstance->LevelChallengeClaimed;

	return true;
}

bool UBaseGameInstance::HasGameSave(const FString& SlotName, int32 InUserIndex) const
{
	return UGameplayStatics::DoesSaveGameExist(SlotName, InUserIndex);
}

//--------------------------------------------------------------//
// Level Change Functions
//--------------------------------------------------------------//
FName UBaseGameInstance::GetCurrentLevel() const
{
	return LevelCurrent;
}

void UBaseGameInstance::ChangeLevelPrep(FName LevelName, FVector SpawnLocation, FRotator SpawnRotation)
{
	NextLevelSpawnLocation = SpawnLocation;
	NextLevelSpawnRotation = SpawnRotation;
	LevelCurrent = LevelName;
}

void UBaseGameInstance::ChangeLevel()
{
	UWorld* World = GEngine->GetWorldFromContextObject(this, EGetWorldErrorMode::LogAndReturnNull);
	if (World == nullptr)
	{
		return;
	}

	FString Cmd = LevelCurrent.ToString();
	GEngine->SetClientTravel(World, *Cmd, ETravelType::TRAVEL_Absolute);
}

bool UBaseGameInstance::GetNextLevelSpawn(FVector& OutSpawnLocation, FRotator& OutSpawnRotation)
{
	if (NextLevelSpawnLocation.IsZero())
	{
		return false;
	}

	OutSpawnLocation = NextLevelSpawnLocation;
	OutSpawnRotation = NextLevelSpawnRotation;

	NextLevelSpawnLocation = FVector::Zero();
	NextLevelSpawnRotation = FRotator::MakeFromEuler(FVector::ZeroVector);
	return true;
}

void UBaseGameInstance::StartLevel(FName LevelName, FDateTime StartTime)
{
	if (LevelTimesToBeat.Contains(LevelName))
	{
		LevelCurrent = LevelName;
		LevelStartTime = StartTime;
		SparePartsCollected = 0;
		SparePartsNew = 0;
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("No time to beat set for level %s."), *LevelName.ToString());
	}
}

void UBaseGameInstance::SubmitLevel(FName LevelName, FDateTime StopTime)
{
	if (LevelCurrent == LevelName)
	{
		bool bHasBeatLevel = IsLevelChallengeClaimed(LevelName, ChallengeType::LEVEL_COMPLETED);
		if (!bHasBeatLevel)
		{
			SetChallengeCompleted(LevelName, ChallengeType::LEVEL_COMPLETED);
			AddGoldParts(1);
		}

		LevelTimeCurrent = StopTime - LevelStartTime;
		
		bool bChallengeTime = HandleChallengeTime(LevelTimeCurrent);
		bool bChallengeParts = HandleChallengeParts();
		HandleChallengeMastery(bChallengeTime && bChallengeParts);

		SaveGame();
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("Submitted level name does not match the current level name."));
	}
}

//--------------------------------------------------------------//
// Player Progression Public Functions
//--------------------------------------------------------------//
void UBaseGameInstance::CollectSpareParts(int32 PartsID)
{
	SparePartsCollected++;

	auto& LevelPartsClaimedForLevel = LevelPartsClaimed.FindOrAdd(LevelCurrent);

	if(!LevelPartsClaimedForLevel.Contains(PartsID))
	{
		LevelPartsClaimedForLevel.Add(PartsID, true);
		SparePartsNew++;
	}
}

int UBaseGameInstance::GetSpareParts() const
{
	return SpareParts;
}

int UBaseGameInstance::GetGoldParts() const
{
	return GoldParts;
}

int UBaseGameInstance::GetSparePartsGained() const
{
	return SparePartsCollected;
}

FTimespan UBaseGameInstance::GetLevelCurrentTime() const
{
	return LevelTimeCurrent;
}

FTimespan UBaseGameInstance::GetLevelChallengeTime(FName LevelName) const
{
	if(LevelTimesToBeat.Contains(LevelName))
	{
		return LevelTimesToBeat[LevelName];
	}

	return FTimespan();
}

FTimespan UBaseGameInstance::GetLevelBestTime(FName LevelName) const
{
	if(LevelTimesBest.Contains(LevelName))
	{
		return LevelTimesBest[LevelName];
	}

	return FTimespan();
}

bool UBaseGameInstance::IsLevelChallengeClaimed(FName LevelName, ChallengeType Type) const
{
	bool bChallengeClaimed = false;

	if (LevelChallengeClaimed.Contains(LevelName))
	{
		const FLevelChallengeStatus& ChallengeStatus = LevelChallengeClaimed[LevelName];
		if (ChallengeStatus.Contains(Type))
		{
			bChallengeClaimed = ChallengeStatus[Type];
		}
	}
	return bChallengeClaimed;
}

bool UBaseGameInstance::IsLevelChallengeComplete(FName LevelName) const
{
	return false;
}

//--------------------------------------------------------------//
// Player Progression Utility Functions
//--------------------------------------------------------------//
void UBaseGameInstance::SetSpareParts(int32 Amount)
{
	SpareParts = Amount;
}

void UBaseGameInstance::AddSpareParts(int32 Amount)
{
	SpareParts += Amount;
}

void UBaseGameInstance::SetGoldParts(int32 Amount)
{
	GoldParts = Amount;
}

void UBaseGameInstance::AddGoldParts(int32 Amount)
{
	GoldParts += Amount;
}

void UBaseGameInstance::FailChallenge()
{
	bChallengeFailedByDeath = true;
}

void UBaseGameInstance::SetBothParts(int32 SpareAmount, int32 GoldAmount)
{
	SetSpareParts(SpareAmount);
	SetGoldParts(GoldAmount);
}

void UBaseGameInstance::SetChallengeCompleted(FName LevelName, ChallengeType Type)
{
	auto& ChallengeStatus = LevelChallengeClaimed.FindOrAdd(LevelName);
	ChallengeStatus.Add(Type, true);
}

bool UBaseGameInstance::HandleChallengeTime(FTimespan Time)
{
	// Update the best time for the level if it's a new record
	if (LevelTimesBest.Contains(LevelCurrent))
	{
		FTimespan BestTime = LevelTimesBest[LevelCurrent];
		if (LevelTimeCurrent < BestTime)
		{
			LevelTimesBest[LevelCurrent] = LevelTimeCurrent;
		}
	}
	else
	{
		LevelTimesBest.Add(LevelCurrent, LevelTimeCurrent);
	}

	//Check if the player completed the time challenge and if they have already claimed it
	if (LevelTimesToBeat.Contains(LevelCurrent))
	{
		FTimespan TimeToBeat = LevelTimesToBeat[LevelCurrent];
		bool bChallengeCompleted = LevelTimeCurrent <= TimeToBeat;
		bool bChallengeClaimed = IsLevelChallengeClaimed(LevelCurrent, ChallengeType::LEVEL_TIME_CHALLENGE);

		if (bChallengeCompleted && !bChallengeClaimed)
		{
			SetChallengeCompleted(LevelCurrent, ChallengeType::LEVEL_TIME_CHALLENGE);
			AddGoldParts(1);
		}

		return bChallengeCompleted;
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("No time to beat set for level %s."), *LevelCurrent.ToString());
	}
	
	return false;
}

bool UBaseGameInstance::HandleChallengeParts()
{
	// Update the best parts collected for the level if it's a new record
	if (LevelPartsBest.Contains(LevelCurrent))
	{
		int BestPartsCollected = LevelPartsBest[LevelCurrent];
		if (SparePartsCollected > BestPartsCollected)
		{
			LevelPartsBest[LevelCurrent] = SparePartsCollected;
		}
	}
	else
	{
		LevelPartsBest.Add(LevelCurrent, SparePartsCollected);
	}

	// Check if the player completed the parts challenge and if they have already claimed it
	if (LevelPartsToCollect.Contains(LevelCurrent))
	{
		int PartsToCollect = LevelPartsToCollect[LevelCurrent];
		bool bChallengeCompleted = SparePartsCollected >= PartsToCollect;
		bool bChallengeClaimed = IsLevelChallengeClaimed(LevelCurrent, ChallengeType::LEVEL_PARTS_CHALLENGE);

		if (bChallengeCompleted && !bChallengeClaimed)
		{
			SetChallengeCompleted(LevelCurrent, ChallengeType::LEVEL_PARTS_CHALLENGE);
			AddGoldParts(1);
		}

		return bChallengeCompleted;
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("No parts to collect set for level %s."), *LevelCurrent.ToString());
	}
	return false;
}

void UBaseGameInstance::HandleChallengeMastery(bool bOtherChallengeSuccess)
{
	if(!bChallengeFailedByDeath && bOtherChallengeSuccess)
	{
		bool bChallengeClaimed = IsLevelChallengeClaimed(LevelCurrent, ChallengeType::LEVEL_MASTERY_CHALLENGE);
		if(!bChallengeClaimed)
		{
			SetChallengeCompleted(LevelCurrent, ChallengeType::LEVEL_MASTERY_CHALLENGE);
			AddGoldParts(1);
		}
	}
}