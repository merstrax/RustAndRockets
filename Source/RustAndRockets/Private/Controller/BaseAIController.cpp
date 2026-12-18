// Fill out your copyright notice in the Description page of Project Settings.
#include "Controller/BaseAIController.h"
#include "Actors/BaseEnemy.h"
#include "Actors/BasePlayer.h"

#include "BehaviorTree/BehaviorTree.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "BehaviorTree/BlackboardData.h"
#include "BrainComponent.h"
#include "Perception/AIPerceptionComponent.h"
#include "Perception/AISenseConfig_Sight.h"
#include "Perception/AISense_Sight.h"


ABaseAIController::ABaseAIController()
{
    UAIPerceptionComponent* Perception = CreateDefaultSubobject<UAIPerceptionComponent>(TEXT("EnemyPerception"));
    SetPerceptionComponent(*Perception);

    SightConfig = CreateDefaultSubobject<UAISenseConfig_Sight>(TEXT("EnemySight"));
    SightConfig->PeripheralVisionAngleDegrees = 180.f;
    SightConfig->DetectionByAffiliation.bDetectEnemies = true;
    SightConfig->DetectionByAffiliation.bDetectFriendlies = true;
    SightConfig->DetectionByAffiliation.bDetectNeutrals = true;

    Perception->ConfigureSense(*SightConfig);
    Perception->SetDominantSense(UAISense_Sight::StaticClass());
}

void ABaseAIController::OnPossess(APawn* InPawn)
{
    Super::OnPossess(InPawn);
    if (InPawn->HasActorBegunPlay()) StartEnemyAI();
}

void ABaseAIController::OnUnPossess()
{
    StopEnemyAI();
    Super::OnUnPossess();
}

void ABaseAIController::StartEnemyAI()
{
    ABaseEnemy* Enemy = Cast<ABaseEnemy>(GetPawn());
    if (!Enemy || Enemy->CurrentState == EEnemyState::Dead) return;

    if (!BehaviorTree || !BehaviorTree->BlackboardAsset)
    {
        UE_LOG(LogTemp, Warning, TEXT("%s: Assign a Behavior Tree with a Blackboard on %s."), *GetNameSafe(Enemy), *GetClass()->GetName());
        return;
    }
    
    UAIPerceptionComponent* Perception = GetAIPerceptionComponent();
    SightConfig->SightRadius = Enemy->DetectionRadius;
    SightConfig->LoseSightRadius = FMath::Max(Enemy->DetectionRadius, Enemy->LoseTargetRadius);
    Perception->ConfigureSense(*SightConfig);

    if (!RunBehaviorTree(BehaviorTree))
    {
        UE_LOG(LogTemp, Warning, TEXT("%s: Failed to start %s."), *GetNameSafe(Enemy), *BehaviorTree->GetName());
        return;
    }

    Perception->OnTargetPerceptionUpdated.AddUniqueDynamic(this, &ABaseAIController::HandlePerception);
    RefreshTarget();
}

void ABaseAIController::StopEnemyAI()
{
    GetAIPerceptionComponent()->OnTargetPerceptionUpdated.RemoveDynamic(this, &ABaseAIController::HandlePerception);

    if (GetBrainComponent()) 
    {
        GetBrainComponent()->StopLogic(TEXT("Enemy inactive"));
    }

    if (GetBlackboardComponent()) 
    {
        GetBlackboardComponent()->ClearValue(TargetKey);
    }

    if (ABaseEnemy* Enemy = Cast<ABaseEnemy>(GetPawn()))
    {
        Enemy->ChangeState(EEnemyState::Idle);
        Enemy->StopMovement();
    }
}

void ABaseAIController::HandlePerception(AActor* Actor, FAIStimulus Stimulus)
{
    if (Cast<ABasePlayer>(Actor) && Stimulus.Type == UAISense::GetSenseID<UAISense_Sight>())
    {
        RefreshTarget();
    }
}

ABasePlayer* ABaseAIController::FindVisiblePlayer() const
{
    TArray<AActor*> VisibleActors;
    GetAIPerceptionComponent()->GetCurrentlyPerceivedActors(UAISense_Sight::StaticClass(), VisibleActors);

    for (AActor* Actor : VisibleActors)
    {
        ABasePlayer* Player = Cast<ABasePlayer>(Actor);
        if (IsValid(Player) && Player->IsTargetable()) return Player;
    }
    return nullptr;
}

void ABaseAIController::RefreshTarget()
{
    ABaseEnemy* Enemy = Cast<ABaseEnemy>(GetPawn());
    if (!Enemy || !GetBlackboardComponent() || Enemy->CurrentState == EEnemyState::Dead || Enemy->IsCommitted()) return;

    ABasePlayer* Player = FindVisiblePlayer();
    Enemy->TargetPlayer = Player;
    GetBlackboardComponent()->SetValueAsObject(TargetKey, Player);

    if (Player) 
    {
        Enemy->ChangeState(EEnemyState::Combat);
    }
    else if (Enemy->CurrentState == EEnemyState::Combat) 
    {
        Enemy->ChangeState(EEnemyState::Returning);
    }
}

