// Fill out your copyright notice in the Description page of Project Settings.
#include "Global/BaseGameInstance.h"

#include "Misc/DateTime.h"
#include "Kismet/GameplayStatics.h"

//--------------------------------------------------------------//
// Game Level Functions
//--------------------------------------------------------------//
void UBaseGameInstance::LoadFirstLevel()
{
	if (LoadGame())
	{
		if (IsLevelChallengeClaimed(FirstMapName, ChallengeType::LEVEL_COMPLETED))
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
	UpdateTotalPartsCollected();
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
	UpdateTotalPartsCollected();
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
	SpareParts = -1;
	GoldParts = 0;
	LevelProgressionDataCache.Empty();

	LevelCurrent = NAME_None;
	LevelStartTime = FDateTime();
	LevelTimeCurrent = FTimespan::Zero();
	SparePartsCollected = 0;
	SparePartsBest = 0;
	SparePartsNew = 0;
	bChallengePerfectRun = false;

	NextLevelSpawnLocation = FVector::ZeroVector;
	NextLevelSpawnRotation = FRotator::ZeroRotator;

	for (const FName& LevelName : Levels)
	{
		BuildLevelProgressionData(LevelName);
	}

	UpdateTotalPartsCollected();
}

void UBaseGameInstance::SaveGame(const FString& SlotName, int32 InUserIndex) const
{
	UBaseSaveGame* SaveGameInstance = Cast<UBaseSaveGame>(UGameplayStatics::CreateSaveGameObject(UBaseSaveGame::StaticClass()));

	if (!SaveGameInstance)
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to create SaveGameInstance."));
		return;
	}

	SaveGameInstance->SpareParts = SpareParts;
	SaveGameInstance->GoldParts = GoldParts;
	SaveGameInstance->LevelProgressionDataCache = LevelProgressionDataCache;

	if (!UGameplayStatics::SaveGameToSlot(SaveGameInstance, SlotName, InUserIndex))
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to save slot %s."), *SlotName);
	}
}

bool UBaseGameInstance::LoadGame(const FString& SlotName, int32 InUserIndex)
{
	if (!HasGameSave(SlotName, InUserIndex))
	{
		return false;
	}

	UBaseSaveGame* LoadGameInstance = Cast<UBaseSaveGame>(UGameplayStatics::LoadGameFromSlot(SlotName, InUserIndex));
	if (!LoadGameInstance)
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to load slot %s."), *SlotName);
		return false;
	}

	SpareParts = LoadGameInstance->SpareParts;
	GoldParts = LoadGameInstance->GoldParts;
	LevelProgressionDataCache = LoadGameInstance->LevelProgressionDataCache;

	LevelCurrent = NAME_None;
	LevelStartTime = FDateTime();
	LevelTimeCurrent = FTimespan::Zero();
	SparePartsCollected = 0;
	SparePartsBest = 0;
	SparePartsNew = 0;
	bChallengePerfectRun = false;

	NextLevelSpawnLocation = FVector::ZeroVector;
	NextLevelSpawnRotation = FRotator::ZeroRotator;

	// Restore configuration from the current game, not the save file.
	for (auto& Elem : LevelProgressionDataCache)
	{
		Elem.Value.LevelTimeCurrent = FTimespan::Zero();
		Elem.Value.SparePartsCollected = 0;
		Elem.Value.SparePartsNew = 0;

		BuildLevelProgressionData(Elem.Key);
	}

	// Include levels added since this save was created.
	for (const FName& LevelName : Levels)
	{
		BuildLevelProgressionData(LevelName);
	}

	UpdateTotalPartsCollected();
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
	UpdateTotalPartsCollected();

	if (!LevelTimesToBeat.Contains(LevelName))
	{
		UE_LOG(LogTemp, Warning, TEXT("No time to beat set for level %s."), *LevelName.ToString());
		return;
	}

	LevelCurrent = LevelName;
	LevelStartTime = StartTime;
	LevelTimeCurrent = FTimespan::Zero();
	SparePartsCollected = 0;
	SparePartsNew = 0;
	bChallengePerfectRun = true;

	BuildLevelProgressionData(LevelName);

	const FLevelProgressionData& CachedData = LevelProgressionDataCache[LevelName];
	SparePartsBest = CachedData.PartsStatus.SparePartsBest;

	UpdateLevelProgressionData(LevelName, LevelTimeCurrent, SparePartsCollected, SparePartsNew);
	OnCollectPart.Broadcast(SparePartsCollected, SparePartsBest, SparePartsNew);
}

void UBaseGameInstance::SubmitLevel(FName LevelName, FDateTime StopTime)
{
	if (LevelCurrent != LevelName)
	{
		UE_LOG(LogTemp, Warning, TEXT("Submitted level name does not match the current level name."));
		return;
	}

	if (StopTime < LevelStartTime)
	{
		UE_LOG(LogTemp, Warning, TEXT("Submitted stop time is before the level start time."));
		return;
	}

	LevelTimeCurrent = StopTime - LevelStartTime;

	if (!IsLevelChallengeClaimed(LevelName, ChallengeType::LEVEL_COMPLETED))
	{
		SetChallengeCompleted(LevelName, ChallengeType::LEVEL_COMPLETED);
		AddGoldParts(1);
	}

	const bool bChallengeTime = HandleChallengeTime(LevelTimeCurrent);
	const bool bChallengeParts = HandleChallengeParts();
	HandleChallengeMastery(bChallengeTime && bChallengeParts);

	UpdateLevelProgressionData(LevelName, LevelTimeCurrent, SparePartsCollected, SparePartsNew);
	UpdateTotalPartsCollected();
	SaveGame();
}

//--------------------------------------------------------------//
// Player Progression Public Functions
//--------------------------------------------------------------//
void UBaseGameInstance::CollectSpareParts(int32 PartsID)
{
	if (LevelCurrent.IsNone())
	{
		UE_LOG(LogTemp, Warning, TEXT("Cannot collect spare parts without a current level."));
		return;
	}

	BuildLevelProgressionData(LevelCurrent);

	FLevelProgressionData& CachedData = LevelProgressionDataCache[LevelCurrent];

	SparePartsCollected++;

	// A stored false value should still count as an unclaimed part.
	if (!CachedData.PartsStatus[PartsID])
	{
		CachedData.PartsStatus.Add(PartsID, true);
		SparePartsNew++;
	}

	UpdateLevelProgressionData(LevelCurrent, LevelTimeCurrent, SparePartsCollected, SparePartsNew);

	OnCollectPart.Broadcast(SparePartsCollected, SparePartsBest, SparePartsNew);
}

void UBaseGameInstance::AddSpareParts(int32 Amount)
{
	SpareParts += Amount;
	UpdateTotalPartsCollected();
}

void UBaseGameInstance::AddGoldParts(int32 Amount)
{
	GoldParts += Amount;
	UpdateTotalPartsCollected();
}

int UBaseGameInstance::GetSparePartsGained() const
{
	return SparePartsNew;
}

FTimespan UBaseGameInstance::GetLevelCurrentTime() const
{
	return LevelTimeCurrent;
}

FTimespan UBaseGameInstance::GetLevelChallengeTime(FName LevelName) const
{
	const FTimespan& TimeToBeat = LevelTimesToBeat.Contains(LevelName) ? LevelTimesToBeat[LevelName] : FTimespan::Zero();
	return TimeToBeat;
}

int32 UBaseGameInstance::GetLevelBestParts() const
{
	const FLevelProgressionData* CachedData = LevelProgressionDataCache.Find(LevelCurrent);
	return CachedData ? CachedData->PartsStatus.SparePartsBest : 0;
}

FTimespan UBaseGameInstance::GetLevelBestTime(FName LevelName) const
{
	const FLevelProgressionData* CachedData = LevelProgressionDataCache.Find(LevelName);
	return CachedData ? CachedData->LevelTimeBest : FTimespan::Zero();
}

bool UBaseGameInstance::IsLevelChallengeClaimed(FName LevelName, ChallengeType Type) const
{
	const FLevelProgressionData* CachedData = LevelProgressionDataCache.Find(LevelName);
	return CachedData && CachedData->ChallengeStatus[Type];
}

bool UBaseGameInstance::IsLevelChallengeComplete(FName LevelName) const
{
	return IsLevelChallengeClaimed(LevelName, ChallengeType::LEVEL_COMPLETED)
		&& IsLevelChallengeClaimed(LevelName, ChallengeType::LEVEL_TIME_CHALLENGE)
		&& IsLevelChallengeClaimed(LevelName, ChallengeType::LEVEL_PARTS_CHALLENGE)
		&& IsLevelChallengeClaimed(LevelName, ChallengeType::LEVEL_MASTERY_CHALLENGE);
}

void UBaseGameInstance::FailChallenge()
{
	if (LevelCurrent.IsNone())
	{
		UE_LOG(LogTemp, Warning, TEXT("Cannot fail challenge without a current level."));
		return;
	}
	bChallengePerfectRun = false;
}

FLevelProgressionData UBaseGameInstance::GetLevelProgressionData(FName LevelName) const
{
	const FLevelProgressionData* CachedData = LevelProgressionDataCache.Find(LevelName);
	FLevelProgressionData Data = CachedData ? *CachedData : FLevelProgressionData{};

	Data.LevelTimeToBeat = GetLevelChallengeTime(LevelName);

	const int* PartsToCollect = LevelPartsToCollect.Find(LevelName);
	Data.SparePartsTotal = PartsToCollect ? *PartsToCollect : 0;

	return Data;
}

void UBaseGameInstance::SetChallengeCompleted(FName LevelName, ChallengeType Type)
{
	BuildLevelProgressionData(LevelName);

	FLevelProgressionData& CachedData = LevelProgressionDataCache[LevelName];
	CachedData.ChallengeStatus.Add(Type, true);
}

bool UBaseGameInstance::HandleChallengeTime(FTimespan Time)
{
	BuildLevelProgressionData(LevelCurrent);

	FLevelProgressionData& CachedData = LevelProgressionDataCache[LevelCurrent];

	// Zero means no recorded best time. Only completed runs update it.
	if (Time > FTimespan::Zero() && (CachedData.LevelTimeBest == FTimespan::Zero() || Time < CachedData.LevelTimeBest))
	{
		CachedData.LevelTimeBest = Time;
	}

	const FTimespan* TimeToBeat = LevelTimesToBeat.Find(LevelCurrent);
	if (!TimeToBeat)
	{
		UE_LOG(LogTemp, Warning, TEXT("No time to beat set for level %s."), *LevelCurrent.ToString());
		return false;
	}

	const bool bChallengeCompleted = Time <= *TimeToBeat;
	if (bChallengeCompleted && !IsLevelChallengeClaimed(LevelCurrent, ChallengeType::LEVEL_TIME_CHALLENGE))
	{
		SetChallengeCompleted(LevelCurrent, ChallengeType::LEVEL_TIME_CHALLENGE);
	}

	return bChallengeCompleted;
}

bool UBaseGameInstance::HandleChallengeParts()
{
	BuildLevelProgressionData(LevelCurrent);

	FLevelProgressionData& CachedData = LevelProgressionDataCache[LevelCurrent];
	CachedData.PartsStatus.SparePartsBest = FMath::Max(CachedData.PartsStatus.SparePartsBest, SparePartsCollected);

	SparePartsBest = CachedData.PartsStatus.SparePartsBest;

	const int* PartsToCollect = LevelPartsToCollect.Find(LevelCurrent);
	if (!PartsToCollect)
	{
		UE_LOG(LogTemp, Warning, TEXT("No parts to collect set for level %s."), *LevelCurrent.ToString());
		return false;
	}

	const bool bChallengeCompleted = SparePartsCollected >= *PartsToCollect;

	if (bChallengeCompleted
		&& !IsLevelChallengeClaimed(LevelCurrent, ChallengeType::LEVEL_PARTS_CHALLENGE))
	{
		SetChallengeCompleted(LevelCurrent, ChallengeType::LEVEL_PARTS_CHALLENGE);
	}

	return bChallengeCompleted;
}

void UBaseGameInstance::HandleChallengeMastery(bool bOtherChallengeSuccess)
{
	if (bChallengePerfectRun && bOtherChallengeSuccess && !IsLevelChallengeClaimed(LevelCurrent, ChallengeType::LEVEL_MASTERY_CHALLENGE))
	{
		SetChallengeCompleted(LevelCurrent, ChallengeType::LEVEL_MASTERY_CHALLENGE);
	}
}

void UBaseGameInstance::BuildLevelProgressionData(FName LevelName)
{
	FLevelProgressionData& CachedData = LevelProgressionDataCache.FindOrAdd(LevelName);

	// Refresh configuration without replacing persistent progression.
	CachedData.LevelTimeToBeat = GetLevelChallengeTime(LevelName);

	const int* PartsToCollect = LevelPartsToCollect.Find(LevelName);
	CachedData.SparePartsTotal = PartsToCollect ? *PartsToCollect : 0;
}

void UBaseGameInstance::UpdateLevelProgressionData(FName LevelName, FTimespan CurrentTime, int CurrentPartsCollected, int NewPartsCollected)
{
	BuildLevelProgressionData(LevelName);

	FLevelProgressionData& CachedData = LevelProgressionDataCache[LevelName];
	CachedData.LevelTimeCurrent = CurrentTime;
	CachedData.SparePartsCollected = CurrentPartsCollected;
	CachedData.SparePartsNew = NewPartsCollected;
}

void UBaseGameInstance::UpdateTotalPartsCollected()
{
	SpareParts = 0;
	GoldParts = 0;
	for (const auto& Elem : LevelProgressionDataCache)
	{
		const FLevelProgressionData& Data = Elem.Value;
		SpareParts += Data.PartsStatus.GetUniquePartsCollected();
		if (IsLevelChallengeClaimed(Elem.Key, ChallengeType::LEVEL_COMPLETED))
		{
			GoldParts++;
		}
		if (IsLevelChallengeClaimed(Elem.Key, ChallengeType::LEVEL_TIME_CHALLENGE))
		{
			GoldParts++;
		}
		if (IsLevelChallengeClaimed(Elem.Key, ChallengeType::LEVEL_PARTS_CHALLENGE))
		{
			GoldParts++;
		}
		if (IsLevelChallengeClaimed(Elem.Key, ChallengeType::LEVEL_MASTERY_CHALLENGE))
		{
			GoldParts++;
		}
	}
	OnUpdateParts.Broadcast(SpareParts, GoldParts);
}