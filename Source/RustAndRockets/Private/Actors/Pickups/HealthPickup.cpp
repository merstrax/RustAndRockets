// Fill out your copyright notice in the Description page of Project Settings.


#include "Actors/Pickups/HealthPickup.h"
#include "Actors/BasePlayer.h"

void AHealthPickup::HandlePickup(AActor* OtherActor, const FHitResult& Hit)
{
	ABasePlayer* Player = Cast<ABasePlayer>(OtherActor);
	if (Player)
	{
		Player->ReplinishHealth(HealAmount);
		if (bDoRestoreAll)
		{
			Player->ReplinishAllResources();
		}
	}
}
