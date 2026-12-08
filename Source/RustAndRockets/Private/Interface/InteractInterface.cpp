// Fill out your copyright notice in the Description page of Project Settings.
#include "Interface/InteractInterface.h"
#include "Actors/BasePlayer.h"

void IInteractInterface::DoInteract(AActor* OtherActor)
{
	ABasePlayer* MyPlayer = Cast<ABasePlayer>(OtherActor);
	if (MyPlayer && CanInteract(MyPlayer))
	{
		HandleInteract(MyPlayer);
	}
}