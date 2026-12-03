// Fill out your copyright notice in the Description page of Project Settings.


#include "AI/ThwackerEnemy.h"

#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Components/HealthComponent.h"
#include "Components/CapsuleComponent.h"
#include "BrainComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"

// Sets default values
AThwackerEnemy::AThwackerEnemy()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	GetCharacterMovement()->MaxWalkSpeed = 300.0f;

	GetCharacterMovement()->bOrientRotationToMovement = true;

	bUseControllerRotationYaw = false;

	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;

}

bool AThwackerEnemy::StartAttack()
{
    if (bIsAttacking)
    {
        return false;
    }

    AAIController* AI =
        Cast<AAIController>(GetController());

    if (!AI)
    {
        return false;
    }

    AActor* Target = nullptr;

    if (UBlackboardComponent* BB =
        AI->GetBlackboardComponent())
    {
        Target = Cast<AActor>(
            BB->GetValueAsObject(TEXT("TargetActor"))
        );
    }

    if (!IsValid(Target))
    {
        return false;
    }

    if (FVector::Dist2D(
        GetActorLocation(),
        Target->GetActorLocation()) > AttackRange)
    {
        return false;
    }

    bIsAttacking = true;

    AI->StopMovement();

    FVector Direction =
        Target->GetActorLocation() - GetActorLocation();

    Direction.Z = 0.f;

    if (!Direction.IsNearlyZero())
    {
        SetActorRotation(Direction.Rotation());
    }

    if (AttackMontage)
    {
        PlayAnimMontage(AttackMontage);
    }

    BP_OnAttackStarted();

    GetWorldTimerManager().SetTimer(
        AttackHitTimer,
        this,
        &AThwackerEnemy::PerformAttackHit,
        FMath::Max(0.01f, AttackWindup),
        false
    );

    GetWorldTimerManager().SetTimer(
        AttackCooldownTimer,
        this,
        &AThwackerEnemy::FinishAttack,
        FMath::Max(AttackCooldown, AttackWindup + 0.01f),
        false
    );

    return true;
}

// Called when the game starts or when spawned
void AThwackerEnemy::BeginPlay()
{
	Super::BeginPlay();
	
    if(HealthComponent)
    {
        HealthComponent->OnHurt.AddDynamic(this, &AThwackerEnemy::HandleEnemyHurt);
        HealthComponent->OnDeath.AddDynamic(this, &AThwackerEnemy::HandleEnemyDeath);
	}
}


void AThwackerEnemy::HandleEnemyHurt(float HealthRatio, const UDamageType* DamageType)
{
	UE_LOG(LogTemp, Warning, TEXT("Thwacker Hurt! Health : %.0f%%"), HealthRatio * 100.f);
}

void AThwackerEnemy::HandleEnemyDeath(float HealthRatio)
{
	UE_LOG(LogTemp, Warning, TEXT("Thwacker died"));

    // Prevents any further Attcks
	bIsAttacking = false;

	GetWorldTimerManager().ClearAllTimersForObject(this);

    if(AAIController* AI = Cast<AAIController>(GetController()))
    {
        AI->StopMovement();

        if(UBrainComponent* Brain = AI->GetBrainComponent())
        {
            Brain->StopLogic(TEXT("Enemy Died"));
		}
	}

	// Stop Movement and Disable Movement
    GetCharacterMovement()->StopMovementImmediately();
	GetCharacterMovement()->DisableMovement();

	GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    // Destroy after 3 Seconds
    SetLifeSpan(3.f);
}

// Called every frame
void AThwackerEnemy::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AThwackerEnemy::PerformAttackHit()
{
    AAIController* AI =
        Cast<AAIController>(GetController());

    if (!AI)
    {
        return;
    }

    UBlackboardComponent* BB =
        AI->GetBlackboardComponent();

    if (!BB)
    {
        return;
    }

    AActor* Target = Cast<AActor>(
        BB->GetValueAsObject(TEXT("TargetActor"))
    );

    if (!IsValid(Target))
    {
        return;
    }

    const FVector HitCenter =
        GetActorLocation()
        + GetActorForwardVector() * 95.f
        + FVector(0.f, 0.f, 40.f);

    FCollisionQueryParams Params;
    Params.AddIgnoredActor(this);

    TArray<FHitResult> Hits;

    GetWorld()->SweepMultiByChannel(
        Hits,
        HitCenter,
        HitCenter + GetActorForwardVector(),
        FQuat::Identity,
        ECC_Pawn,
        FCollisionShape::MakeSphere(85.f),
        Params
    );

    for (const FHitResult& Hit : Hits)
    {
        if (Hit.GetActor() == Target)
        {
            UGameplayStatics::ApplyDamage(
                Target,
                AttackDamage,
                GetController(),
                this,
                UDamageType::StaticClass()
            );

            break;
        }
    }
}

void AThwackerEnemy::FinishAttack()
{
	bIsAttacking = false;
}


