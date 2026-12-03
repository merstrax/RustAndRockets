// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Actors/Pickups/BasePickup.h"
#include "FuelPickup.generated.h"

/**
 * 
 */
UCLASS()
class RUSTANDROCKETS_API AFuelPickup : public ABasePickup
{
	GENERATED_BODY()

protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Pickup|Fuel")
	int32 FuelType = 0; // 0 = JetPack Fuel, 1 = AirBurst Charge, 2 = Both

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Pickup|Fuel")
	float FuelAmount = 1.0f; // Percentage of Fuel to Replinish, 1.0 = 100%

protected:
	virtual void HandlePickup(AActor* OtherActor, const FHitResult& Hit) override;
};
