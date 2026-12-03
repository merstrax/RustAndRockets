// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "Perception/AIPerceptionTypes.h"
#include "EnemyAIController.generated.h"

/**
 * 
 */

class UBehaviorTree;
class AActor;
class UBlackboardComponent;
class UAIPerceptionComponent;
class UAISenseConfig_Sight;

UCLASS()
class RUSTANDROCKETS_API AEnemyAIController : public AAIController
{
	GENERATED_BODY()
	

public:
	AEnemyAIController();

	virtual void OnPossess(APawn* InPawn) override;

	virtual void OnUnPossess() override;

	UFUNCTION(BlueprintPure, Category = "EnemyAI")
	AActor* GetTargetActor() const;

protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "EnemyAI|Behavior Tree")
	TObjectPtr<UBehaviorTree> BehaviorTreeAsset;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "EnemyAI|Perception")
	TObjectPtr<UAIPerceptionComponent> EnemyPerception;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "EnemyAI|Perception")
	TObjectPtr<UAISenseConfig_Sight> SightConfig;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "EnemyAI|Sight")
	float SightRadius = 1200.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "EnemyAI|Sight")
	float LoseSightRadius = 1500.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "EnemyAI|Sight")
	float PeripheralVisionAngle = 45.0f;

	UPROPERTY(EditDefaultsOnly, Category = "EnemyAI|Blackboard")
	FName TargetActorKey = TEXT("TargetActor");

	UPROPERTY(EditDefaultsOnly, Category = "EnemyAI|Blackboard")
	FName HasTargetKey = TEXT("HasTarget");

	UFUNCTION()
	void OnTargetPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus);

	void SetTargetActor(AActor* NewTarget);
	void ClearTargetActor();

private:
	TWeakObjectPtr<AActor> CurrentTarget;
};
