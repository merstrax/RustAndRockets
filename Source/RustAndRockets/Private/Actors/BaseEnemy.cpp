// Fill out your copyright notice in the Description page of Project Settings.
#include "Actors/BaseEnemy.h"
#include "Actors/BasePlayer.h"
#include "DamageTypes/PhysicalDamageType.h"

#include "GameFramework/CharacterMovementComponent.h"
#include "Navigation/PathFollowingComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Controller/BaseAIController.h"

ABaseEnemy::ABaseEnemy()
{
    AIControllerClass = ABaseAIController::StaticClass();
    AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
    bUseControllerRotationYaw = false;
    GetCharacterMovement()->bOrientRotationToMovement = true;
}

void ABaseEnemy::BeginPlay()
{
    Super::BeginPlay();

    HomeLocation = GetActorLocation();
    PatrolDestination = HomeLocation + GetActorForwardVector().GetSafeNormal2D() * PatrolDistance;

    if (ABaseAIController* AI = Cast<ABaseAIController>(GetController()))
    {
        AI->StartEnemyAI();
    }
}

bool ABaseEnemy::IsTargetable() const
{
    return CurrentState != EEnemyState::Dead && Super::IsTargetable();
}

void ABaseEnemy::StopMovement()
{
    if (AAIController* AI = Cast<AAIController>(GetController()))
    {
        AI->StopMovement();
    }

    GetCharacterMovement()->StopMovementImmediately();
}

void ABaseEnemy::FaceTarget()
{
    const FVector Direction = (TargetPlayer->GetActorLocation() - GetActorLocation()).GetSafeNormal2D();
    if (!Direction.IsNearlyZero())
    {
        SetActorRotation(Direction.Rotation());
    }
}

void ABaseEnemy::DamagePlayer()
{
    UGameplayStatics::ApplyDamage(TargetPlayer, ContactDamage, GetController(), this, UPhysicalDamageType::StaticClass());
}

void ABaseEnemy::ChangeState(EEnemyState NewState)
{
    if (CurrentState == NewState || CurrentState == EEnemyState::Dead) return;
    if (CurrentState == EEnemyState::Combat) 
    {
        ExitCombat();
    }

    StopMovement();

    CurrentState = NewState;
    bHeadingHome = false;
    WaitUntil = 0.0;

    if (NewState != EEnemyState::Combat) 
    {
        TargetPlayer = nullptr;
    }

    OnEnemyStateChanged(NewState);
}

void ABaseEnemy::NavigateRoute()
{
    AAIController* AI = Cast<AAIController>(GetController());
    if (!AI) return;
    if (GetWorld()->GetTimeSeconds() < WaitUntil || AI->GetMoveStatus() != EPathFollowingStatus::Idle) return;

    GetCharacterMovement()->MaxWalkSpeed = PatrolSpeed;

    const FVector Goal = CurrentState == EEnemyState::Returning || bHeadingHome ? HomeLocation : PatrolDestination;
	auto MoveResult = AI->MoveToLocation(Goal, 15.0f, false, true, true, false, nullptr, false);

    if (MoveResult == EPathFollowingRequestResult::AlreadyAtGoal)
    {
        if (CurrentState == EEnemyState::Returning) 
        {
            ChangeState(EEnemyState::Idle);
        }
        else
        {
            bHeadingHome = !bHeadingHome;
        }

        WaitUntil = GetWorld()->GetTimeSeconds() + PatrolWaitTime;
    }
}

void ABaseEnemy::HandleDeath(float HealthPercent)
{
    ChangeState(EEnemyState::Dead);
    if (ABaseAIController* AI = Cast<ABaseAIController>(GetController()))
    {
        AI->StopEnemyAI();
    }
    GetCharacterMovement()->DisableMovement();

    Super::HandleDeath(HealthPercent);
}

