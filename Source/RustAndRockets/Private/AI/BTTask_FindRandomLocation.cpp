// Fill out your copyright notice in the Description page of Project Settings.


#include "AI/BTTask_FindRandomLocation.h"

#include "BehaviorTree/BlackboardComponent.h"
#include "AIController.h"
#include "NavigationSystem.h"

UBTTask_FindRandomLocation::UBTTask_FindRandomLocation()
{
	NodeName = TEXT("Find Random Location");

	PatrolLocationKey.AddVectorFilter(this, GET_MEMBER_NAME_CHECKED(UBTTask_FindRandomLocation, PatrolLocationKey));
}

EBTNodeResult::Type UBTTask_FindRandomLocation::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	AAIController* AIController = OwnerComp.GetAIOwner();
	if (!AIController)
	{
		return EBTNodeResult::Failed;
	}

	APawn* Pawn = AIController->GetPawn();
	if (!Pawn)
	{
		return EBTNodeResult::Failed;
	}

	UNavigationSystemV1* NavSys = UNavigationSystemV1::GetCurrent(GetWorld());
	if (!NavSys)
	{
		return EBTNodeResult::Failed;
	}

	FNavLocation RandomLocation;
	const bool bFound = NavSys->GetRandomReachablePointInRadius(
		Pawn->GetActorLocation(),
		PatrolRadius,
		RandomLocation
	);

	if (bFound)
	{
		OwnerComp.GetBlackboardComponent()->SetValueAsVector(
			PatrolLocationKey.SelectedKeyName,
			RandomLocation.Location
		);
		return EBTNodeResult::Succeeded;
	}

	return EBTNodeResult::Failed;
}
