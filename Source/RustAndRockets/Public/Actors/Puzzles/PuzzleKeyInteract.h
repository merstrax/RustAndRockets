// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Actors/Puzzles/BasePuzzle.h"
#include "Interface/InteractInterface.h"
#include "PuzzleKeyInteract.generated.h"

class UBoxComponent;
class ABasePlayer;

UCLASS()
class RUSTANDROCKETS_API APuzzleKeyInteract : public ABasePuzzle, public IInteractInterface
{
	GENERATED_BODY()

public:
	APuzzleKeyInteract();

protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Puzzle")
	TObjectPtr<UStaticMeshComponent> PuzzleInteractMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UBoxComponent> BoxCollision;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Interact")
	FText InteractText;

	virtual void BeginPlay() override;

	virtual void HandleInteract(ABasePlayer* PlayerController) override;

private:
	UFUNCTION()
	void BindOverlap(UPrimitiveComponent* OverlapComponent, AActor* OtherActor, UPrimitiveComponent* OtherComponent, int32 OtherBodyIndex, bool FromSweep, const FHitResult& Hit);

	UFUNCTION()
	void ResetInteractObject(UPrimitiveComponent* OverlapComponent, AActor* OtherActor, UPrimitiveComponent* OtherComponent, int32 OtherBodyIndex);
};
