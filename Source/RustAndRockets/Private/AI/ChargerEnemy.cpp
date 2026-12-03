// Fill out your copyright notice in the Description page of Project Settings.


#include "AI/ChargerEnemy.h"
#include "AIController.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"


// Sets default values
AChargerEnemy::AChargerEnemy()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	GetCharacterMovement()->MaxWalkSpeed = DefaultWalkSpeed;
	GetCharacterMovement()->bOrientRotationToMovement = true;
	bUseControllerRotationYaw = false;
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;

}

// Called when the game starts or when spawned
void AChargerEnemy::BeginPlay()
{
	Super::BeginPlay();
	
	GetCapsuleComponent()->SetNotifyRigidBodyCollision(true);
}

bool AChargerEnemy::StartTelegraph()
{
	if (CurrentState != EChargerState::Idle) {
		return false;
	}

	AAIController* AI = Cast<AAIController>(GetController());
	if (!AI) return false;

	UBlackboardComponent* BB = AI->GetBlackboardComponent();
	AActor* Target = BB ? Cast<AActor>(BB->GetValueAsObject(TEXT("TargetActor"))) : nullptr;
	if (!IsValid(Target)) return false;

	CurrentState = EChargerState::Telegraphing;
	AI->StopMovement();

	// Lock facing direction towards the target

	FVector Direction = (Target->GetActorLocation() - GetActorLocation()).GetSafeNormal2D();
	if (!Direction.IsNearlyZero()) {
		SetActorRotation(Direction.Rotation());
		ChargeDirection = Direction;
	}

	BP_OnTelegraphStarted();

	GetWorldTimerManager().SetTimer(
		TelegraphTimer,
		this,
		&AChargerEnemy::BeginCharge,
		TelegraphDuration,
		false
	);

	return true;
}

void AChargerEnemy::BeginCharge()
{
	CurrentState = EChargerState::Charging;

	GetCharacterMovement()->bOrientRotationToMovement = false;
	GetCharacterMovement()->MaxWalkSpeed = ChargeSpeed;

	BP_OnChargeStarted();


	// Failsafe timer if Charger misses all possibe collisions

	GetWorldTimerManager().SetTimer(
		ChargeAbortTimer,
		[this]() {EnterStun(false); },
		MaxChargeDuration,
		false
	);
}


// Called every frame
void AChargerEnemy::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (CurrentState == EChargerState::Charging) {
		// Drives the character dircectly along the locked vector

		AddMovementInput(ChargeDirection, 1.0f);
	}
}

void AChargerEnemy::NotifyHit(UPrimitiveComponent* MyComp, AActor* Other, UPrimitiveComponent* OtherComp, bool bSelfMoved, FVector HitLocation, FVector HitNormal, FVector NormalImpulse, const FHitResult& Hit)
{
	Super::NotifyHit(MyComp, Other, OtherComp, bSelfMoved, HitLocation, HitNormal, NormalImpulse, Hit);

	if (CurrentState != EChargerState::Charging) {
		return;
	}

	HandleImpact(Other, Hit);
}

void AChargerEnemy::HandleImpact(AActor* HitActor, const FHitResult& Hit)
{
	GetWorldTimerManager().ClearTimer(ChargeAbortTimer);

	APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(this, 0);

	if (HitActor == PlayerPawn) {
		UGameplayStatics::ApplyDamage(
			HitActor,
			ChargeDamage,
			GetController(),
			this,
			UDamageType::StaticClass()
		);
	}

	// Impact with Player, Walls, or Hazard triggers self damage & stun

	EnterStun(true);
}

void AChargerEnemy::EnterStun(bool bHitWallOrHazard)
{
	CurrentState = EChargerState::Stunned;

	GetCharacterMovement()->StopMovementImmediately();

	if (bHitWallOrHazard && SelfStunDamage > 0.0f) {
		UGameplayStatics::ApplyDamage(
			this,
			SelfStunDamage,
			GetController(),
			this,
			UDamageType::StaticClass()
		);
	}

	BP_OnStunned(bHitWallOrHazard);

	GetWorldTimerManager().SetTimer(
		StunTimer,
		this,
		&AChargerEnemy::RecoverFromStun,
		StunDuration,
		false
	);
}

void AChargerEnemy::RecoverFromStun()
{
	GetCharacterMovement()->MaxWalkSpeed = DefaultWalkSpeed;
	GetCharacterMovement()->bOrientRotationToMovement = true;
	CurrentState = EChargerState::Idle;
}


void AChargerEnemy::HandleDeath(float HealthRatio) {
	GetWorldTimerManager().ClearAllTimersForObject(this);
	CurrentState = EChargerState::Idle;
}

