// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BasePuzzle.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FPuzzleCompleteDelegate);

UCLASS()
class RUSTANDROCKETS_API ABasePuzzle : public AActor
{
	GENERATED_BODY()
	
public:
	UPROPERTY(BlueprintAssignable, Category = "Puzzle")
	FPuzzleCompleteDelegate OnPuzzleComplete;

public:	
	// Sets default values for this actor's properties
	ABasePuzzle();

protected:
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "Puzzle")
	int PuzzleID;

	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "Puzzle")
	int KeyID; // -1 means this is not a key

	bool bIsPuzzleSolved = false;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UFUNCTION()
	bool IsPuzzleSolved();

	UFUNCTION()
	virtual void HandlePuzzleComplete();

private:
	TArray<AActor*> ChildrenPuzzleActors;

private:
	UFUNCTION()
	void HandleChildPuzzleComplete();
};
