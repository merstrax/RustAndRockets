// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/DamageComponent.h"
#include "Components/HealthComponent.h"
#include "TimerManager.h"
#include "Kismet/GameplayStatics.h"

// Sets default values for this component's properties
UDamageComponent::UDamageComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = false;

	// ...
}

void UDamageComponent::DealDamage(AActor* Actor)
{
	if (!IsValid(Actor) || !Actor->FindComponentByClass<UHealthComponent>())
	{
		return;
	}
	UGameplayStatics::ApplyDamage(Actor, Damage, nullptr, nullptr, DamageType);
}

void UDamageComponent::StartDamage(AActor* Actor)
{
	if (!IsValid(Actor) || !Actor->FindComponentByClass<UHealthComponent>() || TargetTimers.Contains(Actor))
	{
		return;
	}

	DealDamage(Actor);

	if (DamageRate <= 0.0f)
	{
		return;
	}

	FTimerHandle DamageTimer;
	TargetTimers.Add(Actor, DamageTimer);

	FTimerDelegate DamageDelegate;
	DamageDelegate.BindUObject(this, &UDamageComponent::DealDamage, Actor);

	GetWorld()->GetTimerManager().SetTimer(TargetTimers[Actor], DamageDelegate, DamageRate, true);
}

void UDamageComponent::EndDamage(AActor* Actor)
{
	if (!TargetTimers.Contains(Actor))
	{
		return;
	}

	GetWorld()->GetTimerManager().ClearTimer(TargetTimers[Actor]);
	TargetTimers.Remove(Actor);
}


// Called when the game starts
void UDamageComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}


// Called every frame
void UDamageComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

