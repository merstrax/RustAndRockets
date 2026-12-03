// Fill out your copyright notice in the Description page of Project Settings.


#include "Actors/Hazards/BaseHazard.h"

// Sets default values
ABaseHazard::ABaseHazard()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	DamageComponent = CreateDefaultSubobject<UDamageComponent>(TEXT("DamageComponent"));
}

// Called when the game starts or when spawned
void ABaseHazard::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ABaseHazard::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

