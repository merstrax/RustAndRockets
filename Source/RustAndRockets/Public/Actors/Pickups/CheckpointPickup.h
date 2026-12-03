// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Actors/Pickups/BasePickup.h"
#include "CheckpointPickup.generated.h"

/**
 * 
 */
UCLASS()
class RUSTANDROCKETS_API ACheckpointPickup : public ABasePickup
{
	GENERATED_BODY()
	
protected:
	virtual void HandlePickup(AActor* OtherActor, const FHitResult& Hit) override;
};
