// Fill out your copyright notice in the Description page of Project Settings.
#include "Actors/BaseCharacter.h"
#include "DamageTypes/PhysicalDamageType.h"
#include "DamageTypes/FireDamageType.h"
#include "DamageTypes/ElectricDamageType.h"
#include "TimerManager.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/CharacterMovementComponent.h"

// Sets default values
ABaseCharacter::ABaseCharacter()
{
	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = false;

	GetMesh()->SetRelativeLocation(FVector(0.0f, 0.0f, -90.0f));
	GetMesh()->SetRelativeRotation(FRotator(0.0f, -90.0f, 0.0f));

	HealthComponent = CreateDefaultSubobject<UHealthComponent>(TEXT("HealthComponent"));
}

void ABaseCharacter::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
}

// Called when the game starts or when spawned
void ABaseCharacter::BeginPlay()
{
	Super::BeginPlay();

	if(HealthComponent)
	{
		HealthComponent->OnHurt.AddDynamic(this, &ABaseCharacter::HandleHit);
		HealthComponent->OnDeath.AddDynamic(this, &ABaseCharacter::HandleDeath);
	}
}

// Called every frame
void ABaseCharacter::Tick(float DeltaTime) 
{ 
	Super::Tick(DeltaTime); 
}

// Called to bind functionality to input
void ABaseCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) 
{ 
	Super::SetupPlayerInputComponent(PlayerInputComponent); 
}

void ABaseCharacter::HandleDeath(float HealthPercent)
{
	RemoveAllStatusEffect();
	SetActorEnableCollision(false);

	//TODO: Use Animation Notifies to trigger death events instead of using a timer
	FTimerHandle DeathTimer = FTimerHandle();
	float DeathDelay = 2.0f;
	GetWorld()->GetTimerManager().SetTimer(DeathTimer, [this] {Destroy();}, DeathDelay, false);
}

void ABaseCharacter::HandleHit(float HealthPercent, const UDamageType* DamageType)
{
	ApplyStatusEffect(DamageType);
}

void ABaseCharacter::ApplyStatusEffect(const UDamageType* DamageType)
{
	if (DamageType->IsA<UPhysicalDamageType>())
	{

	}
	else if (DamageType->IsA<UFireDamageType>())
	{
		if(GetWorld()->GetTimerManager().IsTimerActive(BurnDurationTimer) || GetWorld()->GetTimerManager().IsTimerActive(BurnTickTimer))
		{
			GetWorld()->GetTimerManager().ClearTimer(BurnDurationTimer);
			GetWorld()->GetTimerManager().ClearTimer(BurnTickTimer);
		}
		BurnDurationTimer = FTimerHandle();
		GetWorld()->GetTimerManager().SetTimer(BurnDurationTimer, this, &ABaseCharacter::RemoveBurn, BurnDuration, false);
		GetWorld()->GetTimerManager().SetTimer(BurnTickTimer, this, &ABaseCharacter::BurnTick, BurnDamageRate, false);

	}
	else if (DamageType->IsA<UElectricDamageType>())
	{
		ApplyStun();
		GetWorld()->GetTimerManager().SetTimer(StunDurationTimer, this, &ABaseCharacter::RemoveStun, StunDuration, false);
	}
}

void ABaseCharacter::RemoveAllStatusEffect()
{
	GetWorld()->GetTimerManager().ClearTimer(BurnDurationTimer);
	GetWorld()->GetTimerManager().ClearTimer(BurnTickTimer);

	GetWorld()->GetTimerManager().ClearTimer(StunDurationTimer);
	RemoveStun();
}

void ABaseCharacter::BurnTick()
{
	UGameplayStatics::ApplyDamage(this, BurnDamage, nullptr, nullptr, nullptr);

	if(GetWorld()->GetTimerManager().IsTimerActive(BurnDurationTimer))
	{
		GetWorld()->GetTimerManager().SetTimer(BurnTickTimer, this, &ABaseCharacter::BurnTick, BurnDamageRate, false);
	}
}

void ABaseCharacter::RemoveBurn()
{
	GetWorld()->GetTimerManager().ClearTimer(BurnTickTimer);
}

void ABaseCharacter::ApplyStun()
{

}

void ABaseCharacter::RemoveStun()
{

}

bool ABaseCharacter::IsTargetable() const
{
	return true;
}
