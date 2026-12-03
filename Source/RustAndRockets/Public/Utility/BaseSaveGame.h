#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "BaseSaveGame.generated.h"

UENUM()
enum class ChallengeType : uint8
{
	LEVEL_COMPLETED UMETA(DisplayName = "Level Completed"),
	LEVEL_TIME_CHALLENGE UMETA(DisplayName = "Level Time Challenge"),
	LEVEL_PARTS_CHALLENGE UMETA(DisplayName = "Level Parts Challenge"),
	LEVEL_MASTERY_CHALLENGE UMETA(DisplayName = "Level Mastery Challenge - Time, Parts and No Death")
};

//Wrapper struct to hold the status of level challenges completed by the player
USTRUCT(BlueprintType)
struct FLevelChallengeStatus
{
	GENERATED_BODY()

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "LevelChallengeStatus")
	TMap<ChallengeType, bool> ChallengeStatus;

	bool Contains(ChallengeType Type) const
	{
		return ChallengeStatus.Contains(Type);
	}

	bool operator[](ChallengeType Type) const
	{
		if (ChallengeStatus.Contains(Type))
		{
			return ChallengeStatus[Type];
		}
		return false;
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

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "LevelPartsStatus")
	TMap<int, bool> PartsStatus;

	bool Contains(int PartID) const
	{
		return PartsStatus.Contains(PartID);
	}

	bool operator[](int PartID) const
	{
		if (PartsStatus.Contains(PartID))
		{
			return PartsStatus[PartID];
		}
		return false;
	}

	void Add(int PartID, bool bCollected = true)
	{
		PartsStatus.Add(PartID, bCollected);
	}
};

UCLASS(BlueprintType)
class RUSTANDROCKETS_API UBaseSaveGame : public USaveGame
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Save")
	int SpareParts = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Save")
	int GoldParts = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Save")
	TMap<FName, FTimespan> LevelTimesBest;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Save")
	TMap<FName, int> LevelPartsBest;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Save")
	TMap<FName, FLevelPartsStatus> LevelPartsClaimed;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Save")
	TMap<FName, FLevelChallengeStatus> LevelChallengeClaimed;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Save")
	bool bHasBeatFirstLevel = false;
};
