// Fill out your copyright notice in the Description page of Project Settings.


#include "AI/UBTTask_ThwackerAttack.h"

#include "BehaviorTree/BehaviorTreeComponent.h"
#include "AI/ThwackerEnemy.h"
#include "AIController.h"

UUBTTask_ThwackerAttack::UUBTTask_ThwackerAttack()
{
	NodeName = TEXT("Thwacker Attack");
}

EBTNodeResult::Type UUBTTask_ThwackerAttack::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	AAIController* AIController = OwnerComp.GetAIOwner();

	if (!AIController) {
		return EBTNodeResult::Failed;
	}

	AThwackerEnemy* Thwacker = Cast<AThwackerEnemy>(AIController->GetPawn());

	if (!Thwacker) {
		return EBTNodeResult::Failed;
	}

	if (!Thwacker->StartAttack()) {
		return EBTNodeResult::Failed;
	}

	return EBTNodeResult::Succeeded;
}

void UUBTTask_ThwackerAttack::TickTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
	Super::TickTask(OwnerComp, NodeMemory, DeltaSeconds);

	AAIController* AIController = OwnerComp.GetAIOwner();
	if (!AIController)
	{
		FinishLatentTask(OwnerComp, EBTNodeResult::Failed);
		return;
	}

	AThwackerEnemy* Thwacker = Cast<AThwackerEnemy>(AIController->GetPawn());
	if (!Thwacker)
	{
		FinishLatentTask(OwnerComp, EBTNodeResult::Failed);
		return;
	}

	// When FinishAttack() runs on the Thwacker, bIsAttacking becomes false
	if (!Thwacker->IsAttacking())
	{
		FinishLatentTask(OwnerComp, EBTNodeResult::Succeeded);
	}
}

EBTNodeResult::Type UUBTTask_ThwackerAttack::AbortTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	return EBTNodeResult::Aborted;
}
