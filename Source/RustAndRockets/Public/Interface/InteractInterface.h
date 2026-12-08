// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "InteractInterface.generated.h"

class ABasePlayer;

UINTERFACE(MinimalAPI)
class UInteractInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 *
 */
class RUSTANDROCKETS_API IInteractInterface
{
	GENERATED_BODY()

public:
	virtual void DoInteract(AActor* OtherActor);

protected:
	virtual bool CanInteract(AActor* OtherActor) const
	{
		return true;
	}

	virtual void HandleInteract(ABasePlayer* PlayerController) = 0;
};
