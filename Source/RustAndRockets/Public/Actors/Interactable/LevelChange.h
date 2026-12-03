// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Actors/Interactable/BaseInteractable.h"
#include "LevelChange.generated.h"

/**
 * 
 */
UCLASS()
class RUSTANDROCKETS_API ALevelChange : public ABaseInteractable
{
	GENERATED_BODY()
	
protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Level Change")
	FName LevelName;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Level Change")
	FVector SpawnLocation;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Level Change")
	FRotator SpawnRotation;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Level Change")
	bool bShowLevelStats;

private:
	virtual void HandleInteract(ABasePlayer* Player) override;
};
