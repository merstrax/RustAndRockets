// Fill out your copyright notice in the Description page of Project Settings.


#include "AI/EnemyAIController.h"

#include "BehaviorTree/BlackboardComponent.h"
#include "BehaviorTree/BehaviorTreeComponent.h"

#include "Perception/AIPerceptionComponent.h"
#include "Perception/AISenseConfig_Sight.h"
#include "Perception/AISense.h"

#include "Kismet/GameplayStatics.h"
#include "GameFramework/Pawn.h"

AEnemyAIController::AEnemyAIController()
{
	EnemyPerception = CreateDefaultSubobject<UAIPerceptionComponent>(TEXT("EnemyPerception"));

	SetPerceptionComponent(*EnemyPerception);

	SightConfig = CreateDefaultSubobject<UAISenseConfig_Sight>(TEXT("SightConfig"));

	SightConfig->SightRadius = SightRadius;
	SightConfig->LoseSightRadius = LoseSightRadius;
	SightConfig->PeripheralVisionAngleDegrees = PeripheralVisionAngle;

	SightConfig->SetMaxAge(0.0f);

	// Detection types of actors (enemies, neutrals, and friendlies)
	SightConfig->DetectionByAffiliation.bDetectEnemies = true;
	SightConfig->DetectionByAffiliation.bDetectEnemies = true;
	SightConfig->DetectionByAffiliation.bDetectNeutrals = true;

	EnemyPerception->ConfigureSense(*SightConfig);

	EnemyPerception->SetDominantSense(UAISense_Sight::StaticClass());

	EnemyPerception->OnTargetPerceptionUpdated.AddDynamic(this, &AEnemyAIController::OnTargetPerceptionUpdated);
}

void AEnemyAIController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);


	// Apply Sight Settings exposed in the editor

	if (!BehaviorTreeAsset) {
		UE_LOG(LogTemp, Warning, TEXT("%s has no Behavior Tree assigned."), *GetName());

		return;
	}

	// Run the Behavior Tree initializes the Backboard
	// using the Blackboard Asset assigned in the Behavior Tree
	if(!RunBehaviorTree(BehaviorTreeAsset)) 
	{
		UE_LOG(LogTemp, Warning, TEXT("%s failed to run Behavior Tree."), *GetName());

		return;
	}

	ClearTargetActor();

	UE_LOG(LogTemp, Warning, TEXT("%s has run Behavior Tree."), *GetName());
}

void AEnemyAIController::OnUnPossess()
{
	ClearTargetActor();

	StopMovement();

	Super::OnUnPossess();
}


void AEnemyAIController::OnTargetPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus)
{
	if (!IsValid(Actor)) {
		return;
	}


	// For this single player system only target
	// the local player pawn
	APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(this, 0);

	if(Actor != PlayerPawn) 
	{
		return;
	}

	if(Stimulus.WasSuccessfullySensed()) 
	{
		SetTargetActor(Actor);

		UE_LOG(LogTemp, Log, TEXT("Enemy detected player: %s"), * Actor->GetName());
	}
	else if (CurrentTarget.Get() == Actor)
	{
		ClearTargetActor();

		UE_LOG(LogTemp, Log, TEXT("Enemy has lost sight of player"));
	}
}

void AEnemyAIController::SetTargetActor(AActor* NewTarget)
{
	CurrentTarget = NewTarget;
	
	if(UBlackboardComponent* BB = GetBlackboardComponent()) 
	{
		BB->SetValueAsObject(TargetActorKey, NewTarget);

		BB->SetValueAsBool(HasTargetKey, IsValid(NewTarget));
	}
}

AActor* AEnemyAIController::GetTargetActor() const
{
	return CurrentTarget.Get();
}

void AEnemyAIController::ClearTargetActor()
{
	SetTargetActor(nullptr);
}