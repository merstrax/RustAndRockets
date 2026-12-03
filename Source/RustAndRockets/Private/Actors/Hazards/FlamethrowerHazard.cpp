// Fill out your copyright notice in the Description page of Project Settings.


#include "Actors/Hazards/FlamethrowerHazard.h"

AFlamethrowerHazard::AFlamethrowerHazard()
{
	BoxCollision = CreateDefaultSubobject<UBoxComponent>(TEXT("BoxCollision"));
	SetRootComponent(BoxCollision);

	ParticleSystem = CreateDefaultSubobject<UParticleSystemComponent>(TEXT("ParticleSystem"));
	ParticleSystem->SetupAttachment(BoxCollision);
}

void AFlamethrowerHazard::BeginPlay()
{
	Super::BeginPlay();

	BoxCollision->OnComponentBeginOverlap.AddDynamic(this, &AFlamethrowerHazard::HandleBeginOverlap);
	BoxCollision->OnComponentEndOverlap.AddDynamic(this, &AFlamethrowerHazard::HandleEndOverlap);
}

void AFlamethrowerHazard::HandleBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	DamageComponent->StartDamage(OtherActor);
}

void AFlamethrowerHazard::HandleEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	DamageComponent->EndDamage(OtherActor);
}
