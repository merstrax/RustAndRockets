// Fill out your copyright notice in the Description page of Project Settings.
#include "Actors/Interactable/LevelChange.h"
#include "Actors/BasePlayer.h"

void ALevelChange::HandleInteract(ABasePlayer* Player)
{
	if(Player->IsValidLowLevel())
	{
		Player->ChangeLevel(LevelName, SpawnLocation, SpawnRotation, bShowLevelStats);
	}
}
