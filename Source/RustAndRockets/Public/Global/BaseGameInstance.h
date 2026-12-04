// Fill out your copyright notice in the Description page of Project Settings.
#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "Utility/BaseSaveGame.h"
#include "BaseGameInstance.generated.h"

struct FDateTime;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FCollectPartActionType, int32, AmountCurrent, int32, AmountBest, int32, AmountNew);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FUpdatePartActionType, int32, SparePartsCurrent, int32, GoldenPartsCurrent);

UCLASS()
class RUSTANDROCKETS_API UBaseGameInstance : public UGameInstance
{
	GENERATED_BODY()
	
public:
	UPROPERTY(BlueprintAssignable, Category = "Events")
	FCollectPartActionType OnCollectPart;

	UPROPERTY(BlueprintAssignable, Category = "Events")
	FUpdatePartActionType OnUpdateParts;

	UFUNCTION(BlueprintCallable)
	void LoadFirstLevel();

	UFUNCTION(BlueprintCallable)
	void QuitTheGame();

	UFUNCTION(BlueprintCallable)
	void LoadCurrentLevel();

	UFUNCTION(BlueprintCallable)
	void QuitToMenu();
	
	UFUNCTION(BlueprintCallable)
	void NewGame(const FString& SlotName = "PlayerSave", int32 InUserIndex = 0);

	UFUNCTION(BlueprintCallable)
	void SaveGame(const FString& SlotName = "PlayerSave", int32 InUserIndex = 0) const;

	UFUNCTION(BlueprintCallable)
	bool LoadGame(const FString& SlotName = "PlayerSave", int32 InUserIndex = 0);

	UFUNCTION(BlueprintPure)
	bool HasGameSave(const FString& SlotName = "PlayerSave", int32 InUserIndex = 0) const;

	//--------------------------------------------------------------//
	// Level Change Functions
	//--------------------------------------------------------------//
	UFUNCTION(BlueprintPure)
	FName GetCurrentLevel() const;

	UFUNCTION(BlueprintCallable)
	void ChangeLevelPrep(FName LevelName, FVector SpawnLocation, FRotator SpawnRotation);

	UFUNCTION(BlueprintCallable)
	void ChangeLevel();

	UFUNCTION(BlueprintCallable)
	bool GetNextLevelSpawn(FVector& OutSpawnLocation, FRotator& OutSpawnRotation);

	UFUNCTION(BlueprintCallable)
	void StartLevel(FName LevelName, FDateTime StartTime);

	UFUNCTION(BlueprintCallable)
	void SubmitLevel(FName LevelName, FDateTime StopTime);

	//--------------------------------------------------------------//
	// Player Progression Functions
	//--------------------------------------------------------------//
	UFUNCTION(BlueprintCallable)
	void CollectSpareParts(int32 PartsID);

	UFUNCTION(BlueprintPure)
	int GetSpareParts() const { return SpareParts; };

	UFUNCTION(BlueprintPure)
	int GetGoldParts() const { return GoldParts; };

	UFUNCTION(BlueprintPure)
	int GetSparePartsGained() const;

	UFUNCTION(BlueprintPure)
	FTimespan GetLevelCurrentTime() const;

	UFUNCTION(BlueprintPure)
	FTimespan GetLevelChallengeTime(FName LevelName) const;

	UFUNCTION(BlueprintPure)
	int32 GetLevelBestParts() const;

	UFUNCTION(BlueprintPure)
	FTimespan GetLevelBestTime(FName LevelName) const;

	UFUNCTION(BlueprintCallable)
	bool IsLevelChallengeClaimed(FName LevelName, ChallengeType Type) const;
	bool IsLevelChallengeComplete(FName LevelName) const;

	UFUNCTION(BlueprintCallable)
	void AddSpareParts(int32 Amount);

	UFUNCTION(BlueprintCallable)
	void AddGoldParts(int32 Amount);

	UFUNCTION(BlueprintCallable)
	void FailChallenge();

	UFUNCTION(BlueprintCallable)
	FLevelProgressionData GetLevelProgressionData(FName LevelName) const;

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Levels")
	TArray<FName> Levels;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Levels")
	FName WorldMapName = FName("LobbyTown");

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Levels")
	FName FirstMapName = FName("TechBunkerMap");

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "LevelProgression")
	TMap<FName, FTimespan> LevelTimesToBeat;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "LevelProgression")
	TMap<FName, int> LevelPartsToCollect;

protected:
	UFUNCTION(BlueprintCallable)
	void SetChallengeCompleted(FName LevelName, ChallengeType Type);

private:
	// Private Member Variables
	UPROPERTY(VisibleAnywhere, Category = "LevelProgression")
	FName LevelCurrent;

	UPROPERTY(VisibleAnywhere, Category = "Levels")
	int LevelIndex;

	UPROPERTY(VisibleAnywhere, Category = "Levels")
	FVector NextLevelSpawnLocation;

	UPROPERTY(VisibleAnywhere, Category = "Levels")
	FRotator NextLevelSpawnRotation;

	// Persistent Player Progression Variables
	// Total unique spare parts collected throughout the game
	UPROPERTY(VisibleAnywhere, Category = "PlayerProgression")
	int SpareParts = -1;

	// Total golden spare parts collected throughout the game
	UPROPERTY(VisibleAnywhere, Category = "PlayerProgression")
	int GoldParts = 0;

	UPROPERTY(VisibleAnywhere, Category = "LevelProgression")
	TMap<FName, FLevelProgressionData> LevelProgressionDataCache;

	//[TEMP VARIABLES CLEARED ON LEVEL START]
	UPROPERTY(VisibleAnywhere, Category = "LevelProgression")
	FDateTime LevelStartTime;

	UPROPERTY(VisibleAnywhere, Category = "LevelProgression")
	FTimespan LevelTimeCurrent;

	UPROPERTY(VisibleAnywhere, Category = "LevelProgression")
	int SparePartsCollected = 0;

	UPROPERTY(VisibleAnywhere, Category = "LevelProgression")
	int SparePartsBest = 0;

	UPROPERTY(VisibleAnywhere, Category = "LevelProgression")
	int SparePartsNew = 0;

	UPROPERTY(VisibleAnywhere, Category = "LevelProgression")
	bool bChallengePerfectRun = false;

private:
	void LoadLevelSafe(int Index);
	void LoadLevelSafe(FName LevelName);

	bool HandleChallengeTime(FTimespan Time);
	bool HandleChallengeParts();
	void HandleChallengeMastery(bool bOtherChallengeSuccess);
	
	UFUNCTION(BlueprintCallable)
	void BuildLevelProgressionData(FName LevelName);
	void UpdateLevelProgressionData(FName LevelName, FTimespan CurrentTime, int CurrentPartsCollected, int NewPartsCollected);

	void UpdateTotalPartsCollected();
};
