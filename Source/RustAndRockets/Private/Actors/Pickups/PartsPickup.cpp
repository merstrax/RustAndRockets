// Fill out your copyright notice in the Description page of Project Settings.
#include "Actors/Pickups/PartsPickup.h"
#include "Global/BaseGameInstance.h"

void APartsPickup::HandlePickup(AActor* OtherActor, const FHitResult& Hit)
{
	UBaseGameInstance* MyGameInstance = Cast<UBaseGameInstance>(GetGameInstance());
	if (MyGameInstance)
	{
		MyGameInstance->CollectSpareParts(PartID);
	}
}
