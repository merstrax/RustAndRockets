// Fill out your copyright notice in the Description page of Project Settings.
#include "Actors/Pickups/CheckpointPickup.h"
#include "Actors/BasePlayer.h"

void ACheckpointPickup::HandlePickup(AActor* OtherActor, const FHitResult& Hit)
{
	ABasePlayer* Player = Cast<ABasePlayer>(OtherActor);
	if (Player)
	{
		Player->SetCheckpoint(Hit.ImpactPoint);
		//Player->PlayCheckpointSound();
	}
}
