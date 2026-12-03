// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Actors/Pickups/BasePickup.h"
#include "PartsPickup.generated.h"

/**
 * 
 */
UCLASS()
class RUSTANDROCKETS_API APartsPickup : public ABasePickup
{
	GENERATED_BODY()
	
protected:
	UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category = "Levels")
	int PartID = 0;

protected:
	virtual void HandlePickup(AActor* OtherActor, const FHitResult& Hit) override;
};
