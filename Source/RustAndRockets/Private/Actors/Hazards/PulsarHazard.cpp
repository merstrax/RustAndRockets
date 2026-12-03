// Fill out your copyright notice in the Description page of Project Settings.


#include "Actors/Hazards/PulsarHazard.h"
#include "TimerManager.h"

APulsarHazard::APulsarHazard()
{
	SphereCollision = CreateDefaultSubobject<USphereComponent>(TEXT("SphereCollision"));
	SetRootComponent(SphereCollision);
	SphereCollision->InitSphereRadius(100.0f);

	ParticleSystem = CreateDefaultSubobject<UParticleSystemComponent>(TEXT("ParticleSystem"));
	ParticleSystem->SetupAttachment(SphereCollision);
}

void APulsarHazard::BeginPlay()
{
	Super::BeginPlay();

	FTimerHandle PulseTimer;
	GetWorld()->GetTimerManager().SetTimer(PulseTimer, this, &APulsarHazard::Pulse, PulseRate, true);
}

void APulsarHazard::Pulse()
{
	SphereCollision->GetOverlappingActors(OverlappingActors);

	for (int32 i = 0; i < OverlappingActors.Num(); i++)
	{
		DamageComponent->DealDamage(OverlappingActors[i]);
	}
}
