// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "Perception/AIPerceptionTypes.h"
#include "BaseAIController.generated.h"

class ABasePlayer;
class UAISenseConfig_Sight;
class UBehaviorTree;

UCLASS()
class RUSTANDROCKETS_API ABaseAIController : public AAIController
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, Category = "Enemy")
	FName TargetKey = TEXT("TargetPlayer");

public:
    ABaseAIController();

	void StartEnemyAI();
	void StopEnemyAI();

	ABasePlayer* FindVisiblePlayer() const;
	void RefreshTarget();

protected:
	UPROPERTY(VisibleDefaultsOnly, Category = "Enemy|Perception")
	TObjectPtr<UAISenseConfig_Sight> SightConfig;

	UPROPERTY(EditDefaultsOnly, Category = "Enemy")
	TObjectPtr<UBehaviorTree> BehaviorTree;

protected:
	virtual void OnPossess(APawn* InPawn) override;
	virtual void OnUnPossess() override;

	UFUNCTION()
	void HandlePerception(AActor* Actor, FAIStimulus Stimulus);
};
