#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "BaseSaveGame.generated.h"

UENUM(BlueprintType)
enum class ChallengeType : uint8
{
	LEVEL_COMPLETED UMETA(DisplayName = "Level Completed"),
	LEVEL_TIME_CHALLENGE UMETA(DisplayName = "Level Time Challenge"),
	LEVEL_PARTS_CHALLENGE UMETA(DisplayName = "Level Parts Challenge"),
	LEVEL_MASTERY_CHALLENGE UMETA(DisplayName = "Level Mastery Challenge - Time, Parts and No Death")
};

// Wrapper struct to hold the status of level challenges completed by the player
USTRUCT(BlueprintType)
struct FLevelChallengeStatus
{
	GENERATED_BODY()

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, SaveGame, Category = "LevelChallengeStatus")
	TMap<ChallengeType, bool> ChallengeStatus;

	bool Contains(ChallengeType Type) const
	{
		return ChallengeStatus.Contains(Type);
	}

	bool operator[](ChallengeType Type) const
	{
		const bool* bCompleted = ChallengeStatus.Find(Type);
		return bCompleted && *bCompleted;
	}

	void Add(ChallengeType Type, bool bCompleted = true)
	{
		ChallengeStatus.Add(Type, bCompleted);
	}
};

// Wrapper struct to hold the status of level parts collected by the player
USTRUCT(BlueprintType)
struct FLevelPartsStatus
{
	GENERATED_BODY()

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, SaveGame, Category = "LevelPartsStatus")
	int SparePartsBest = 0;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, SaveGame, Category = "LevelPartsStatus")
	TMap<int, bool> PartsStatus;

	bool Contains(int PartID) const
	{
		return PartsStatus.Contains(PartID);
	}

	bool operator[](int PartID) const
	{
		const bool* bCollected = PartsStatus.Find(PartID);
		return bCollected && *bCollected;
	}

	void Add(int PartID, bool bCollected = true)
	{
		PartsStatus.Add(PartID, bCollected);
	}

	int GetUniquePartsCollected() const
	{
		int Total = 0;

		for (const auto& Elem : PartsStatus)
		{
			if (Elem.Value)
			{
				Total++;
			}
		}

		return Total;
	}
};

USTRUCT(BlueprintType)
struct FLevelProgressionData
{
	GENERATED_BODY()

public:
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Transient, Category = "LevelProgression")
	FTimespan LevelTimeCurrent = FTimespan::Zero();

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, SaveGame, Category = "LevelProgression")
	FTimespan LevelTimeBest = FTimespan::Zero();

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Transient, Category = "LevelProgression")
	FTimespan LevelTimeToBeat = FTimespan::Zero();

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Transient, Category = "LevelProgression")
	int SparePartsCollected = 0;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Transient, Category = "LevelProgression")
	int SparePartsNew = 0;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Transient, Category = "LevelProgression")
	int SparePartsTotal = 0;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, SaveGame, Category = "LevelProgression")
	FLevelPartsStatus PartsStatus;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, SaveGame, Category = "LevelProgression")
	FLevelChallengeStatus ChallengeStatus;
};

UCLASS(BlueprintType)
class RUSTANDROCKETS_API UBaseSaveGame : public USaveGame
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, SaveGame, Category = "Save")
	int SpareParts = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, SaveGame, Category = "Save")
	int GoldParts = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, SaveGame, Category = "Save")
	TMap<FName, FLevelProgressionData> LevelProgressionDataCache;
};