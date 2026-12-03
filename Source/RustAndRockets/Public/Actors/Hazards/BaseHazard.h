// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/DamageComponent.h"
#include "BaseHazard.generated.h"

UCLASS()
class RUSTANDROCKETS_API ABaseHazard : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ABaseHazard();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	UDamageComponent* DamageComponent;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
