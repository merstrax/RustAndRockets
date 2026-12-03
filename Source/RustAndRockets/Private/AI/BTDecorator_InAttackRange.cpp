// Fill out your copyright notice in the Description page of Project Settings.


#include "AI/BTDecorator_InAttackRange.h"

#include "AIController.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "GameFramework/Pawn.h"

UBTDecorator_InAttackRange::UBTDecorator_InAttackRange()
{
	NodeName = TEXT(" Is In Attack Range");
}

bool UBTDecorator_InAttackRange::CalculateRawConditionValue(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) const
{
	AAIController* AIController = OwnerComp.GetAIOwner();

	if(!AIController) {
		return false;
	}

	APawn* Enemy = AIController->GetPawn();

	UBlackboardComponent* Blackboard = OwnerComp.GetBlackboardComponent();

	if (!IsValid(Enemy) || !Blackboard) {
		return false;
	}

	AActor* Target = Cast<AActor>(Blackboard->GetValueAsObject("TargetActor"));

	if(!IsValid(Target)) {
		return false;
	}

	const float Distance = FVector::Dist2D(Enemy->GetActorLocation(), Target->GetActorLocation());

	return Distance <= AttackRange;
}
