// Fill out your copyright notice in the Description page of Project Settings.
#include "Components/HealthComponent.h"

UHealthComponent::UHealthComponent()
{

	PrimaryComponentTick.bCanEverTick = false;
}

void UHealthComponent::ResetHealth()
{
	CurrentHealth = MaxHealth;

	AActor* Owner = GetOwner();
	if (Owner)
	{
		Owner->OnTakeAnyDamage.RemoveDynamic(this, &UHealthComponent::HandleDamage);
		Owner->OnTakeAnyDamage.AddDynamic(this, &UHealthComponent::HandleDamage);
	}
}

void UHealthComponent::Heal(float Amount)
{
	CurrentHealth = FMath::Clamp(CurrentHealth + Amount, 0.0f, MaxHealth);
}

// Called when the game starts
void UHealthComponent::BeginPlay()
{
	Super::BeginPlay();

	CurrentHealth = MaxHealth;

	AActor* Owner = GetOwner();
	if (Owner)
	{
		Owner->OnTakeAnyDamage.AddDynamic(this, &UHealthComponent::HandleDamage);
	}
}

void UHealthComponent::HandleDamage(AActor* DamagedActor, float Damage, const UDamageType* DamageType, AController* InstigatedBy, AActor* DamageCauser)
{
	CurrentHealth = FMath::Clamp(CurrentHealth - Damage, 0.0f, MaxHealth);
	//UE_LOG(LogTemp, Log, TEXT("HP: %.1f | %.1f %s damage taken"), CurrentHealth, Damage, *DamageType->GetClass()->GetName());

	if (CurrentHealth > 0.0f)
	{
		if (Damage > 0.0f)
		{
			OnHurt.Broadcast(CurrentHealth, DamageType);
		}
	}
	else
	{
		AActor* Owner = GetOwner();
		if (Owner)
		{
			Owner->OnTakeAnyDamage.RemoveDynamic(this, &UHealthComponent::HandleDamage);
		}

		OnDeath.Broadcast(0.0f);
	}
}