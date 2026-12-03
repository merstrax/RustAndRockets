// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Actors/Hazards/BaseHazard.h"
#include "Components/SphereComponent.h"
#include "Particles/ParticleSystemComponent.h"
#include "PulsarHazard.generated.h"

/**
 * 
 */
UCLASS()
class RUSTANDROCKETS_API APulsarHazard : public ABaseHazard
{
	GENERATED_BODY()

public:
	APulsarHazard();

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	USphereComponent* SphereCollision;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	UParticleSystemComponent* ParticleSystem;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	float PulseRate = 2.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TArray<AActor*> OverlappingActors;

	virtual void BeginPlay() override;

private:
	UFUNCTION()
	void Pulse();
};