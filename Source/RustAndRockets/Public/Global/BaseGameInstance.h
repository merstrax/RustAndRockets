// Fill out your copyright notice in the Description page of Project Settings.
#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "Utility/BaseSaveGame.h"
#include "BaseGameInstance.generated.h"

struct FDateTime;

UCLASS()
class RUSTANDROCKETS_API UBaseGameInstance : public UGameInstance
{
	GENERATED_BODY()
	
public:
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
	int GetSpareParts() const;

	UFUNCTION(BlueprintPure)
	int GetGoldParts() const;

	UFUNCTION(BlueprintPure)
	int GetSparePartsGained() const;

	UFUNCTION(BlueprintPure)
	FTimespan GetLevelCurrentTime() const;

	UFUNCTION(BlueprintPure)
	FTimespan GetLevelChallengeTime(FName LevelName) const;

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
	void SetSpareParts(int32 Amount);

	UFUNCTION(BlueprintCallable)
	void SetGoldParts(int32 Amount);

	UFUNCTION(BlueprintCallable)
	void SetBothParts(int32 SpareAmount, int32 GoldAmount);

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
	UPROPERTY(VisibleAnywhere, Category = "PlayerProgression")
	int SpareParts = 0;

	UPROPERTY(VisibleAnywhere, Category = "PlayerProgression")
	int GoldParts = 0;

	UPROPERTY(VisibleAnywhere, Category = "LevelProgression")
	TMap<FName, FTimespan> LevelTimesBest;

	UPROPERTY(VisibleAnywhere, Category = "LevelProgression")
	TMap<FName, int> LevelPartsBest;

	//Need wrapper struct to display in editor, as TMap<FName, TMap<int,bool>> does not display in editor
	UPROPERTY(VisibleAnywhere, Category = "LevelProgression")
	TMap<FName, FLevelPartsStatus> LevelPartsClaimed;

	//Need wrapper struct to display in editor, as TMap<FName, TMap<ChallengeType,bool>> does not display in editor
	UPROPERTY(VisibleAnywhere, Category = "LevelProgression")
	TMap<FName, FLevelChallengeStatus> LevelChallengeClaimed;

	//Per level variables, reset on level start
	UPROPERTY(VisibleAnywhere, Category = "LevelProgression")
	FDateTime LevelStartTime;

	UPROPERTY(VisibleAnywhere, Category = "LevelProgression")
	FTimespan LevelTimeCurrent;

	UPROPERTY(VisibleAnywhere, Category = "LevelProgression")
	int SparePartsCollected = 0;

	UPROPERTY(VisibleAnywhere, Category = "LevelProgression")
	int SparePartsNew = 0;

	UPROPERTY(VisibleAnywhere, Category = "LevelProgression")
	bool bChallengeFailedByDeath = false;

private:
	void LoadLevelSafe(int Index);
	void LoadLevelSafe(FName LevelName);

	bool HandleChallengeTime(FTimespan Time);
	bool HandleChallengeParts();
	void HandleChallengeMastery(bool bOtherChallengeSuccess);
};
