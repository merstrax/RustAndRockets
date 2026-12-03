// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Actors/Pickups/BasePickup.h"
#include "HealthPickup.generated.h"

/**
 * 
 */
UCLASS()
class RUSTANDROCKETS_API AHealthPickup : public ABasePickup
{
	GENERATED_BODY()
	
protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Pickup|Health")
	int32 HealAmount = 1; //  Health to Replenish

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Pickup|Health")
	bool bDoRestoreAll = false; //  Should restore health and fuel resources?

protected:
	virtual void HandlePickup(AActor* OtherActor, const FHitResult& Hit) override;
};
