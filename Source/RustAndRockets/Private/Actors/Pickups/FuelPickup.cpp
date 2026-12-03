// Fill out your copyright notice in the Description page of Project Settings.
#include "Actors/Pickups/FuelPickup.h"
#include "Actors/BasePlayer.h"

void AFuelPickup::HandlePickup(AActor* OtherActor, const FHitResult& Hit)
{
	ABasePlayer* Player = Cast<ABasePlayer>(OtherActor);
	if (Player)
	{
		switch (FuelType)
		{
		case 0:
			Player->ReplinishJetPackFuel(FuelAmount);
			break;

		case 1:
			Player->ReplinishAirBlastCharge(FuelAmount, FuelAmount > 1.0f);
			break;

		case 2:
			Player->ReplinishAllResources();
			break;
		}
	}
}
