// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Actors/Puzzles/BasePuzzle.h"
#include "PuzzleGate.generated.h"

class UStaticMeshComponent;

UCLASS()
class RUSTANDROCKETS_API APuzzleGate : public ABasePuzzle
{
	GENERATED_BODY()
	
public:
	APuzzleGate();

protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Puzzle")
	TObjectPtr<UStaticMeshComponent> PuzzleGateMesh;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Puzzle")
	TObjectPtr<UStaticMeshComponent> PuzzleDoorMesh;

protected:
	virtual void HandlePuzzleComplete() override;
};
