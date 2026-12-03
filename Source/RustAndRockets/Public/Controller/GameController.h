// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "GameController.generated.h"

/**
 * 
 */
UCLASS()
class RUSTANDROCKETS_API AGameController : public APlayerController
{
	GENERATED_BODY()
	
public:
	void BeginPlay() override;
};
