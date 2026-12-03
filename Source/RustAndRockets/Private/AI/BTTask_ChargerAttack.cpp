// Fill out your copyright notice in the Description page of Project Settings.


#include "AI/BTTask_ChargerAttack.h"

#include "AI/ChargerEnemy.h"
#include "AIController.h"
#include "BehaviorTree/BehaviorTreeComponent.h"

UBTTask_ChargerAttack::UBTTask_ChargerAttack()
{
	NodeName = TEXT("Charger Attack");

	bNotifyTick = true;
	bNotifyTaskFinished = true;
}

EBTNodeResult::Type UBTTask_ChargerAttack::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	AAIController* AIController = OwnerComp.GetAIOwner();
	if (!AIController) {
		return EBTNodeResult::Failed;
	}

	AChargerEnemy* Charger = Cast<AChargerEnemy>(AIController->GetPawn());
	if (!Charger) {
		return EBTNodeResult::Failed;
	}

	if (!Charger->StartTelegraph()) {
		return EBTNodeResult::Failed;
	}

	return EBTNodeResult::InProgress;
}

void UBTTask_ChargerAttack::TickTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
	Super::TickTask(OwnerComp, NodeMemory, DeltaSeconds);

	AAIController* AIController = OwnerComp.GetAIOwner();
	if (!AIController) {
		FinishLatentTask(OwnerComp, EBTNodeResult::Failed);
		return;
	}

	AChargerEnemy* Charger = Cast<AChargerEnemy>(AIController->GetPawn());
	if (!Charger) {
		FinishLatentTask(OwnerComp, EBTNodeResult::Failed);
		return;
	}

	// When RecoverFromStun() executes, the state goes back to idle

	if (Charger->GetChargerState() == EChargerState::Idle) {
		FinishLatentTask(OwnerComp, EBTNodeResult::Succeeded);
	}
}

EBTNodeResult::Type UBTTask_ChargerAttack::AbortTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	// Clean exit if the behavior tree aborts the task 
	// (Either the target died or is out of range)

	return EBTNodeResult::Aborted;
}

