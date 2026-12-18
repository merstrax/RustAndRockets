// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Actors/BaseCharacter.h"
#include "BaseEnemy.generated.h"

class ABasePlayer;

UENUM(BlueprintType)
enum class EEnemyIdleState : uint8 { Guard, Patrol };

UENUM(BlueprintType)
enum class EEnemyState : uint8 { Idle, Combat, Returning, Dead };

UCLASS()
class RUSTANDROCKETS_API ABaseEnemy : public ABaseCharacter
{
	GENERATED_BODY()

public:
	ABaseEnemy();

	virtual bool IsTargetable() const override;

	EEnemyState GetEnemyState() const { return CurrentState; }
	EEnemyIdleState GetIdleState() const { return IdleState; }
	void NavigateRoute();

	friend class ABaseAIController;

protected:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Enemy|Idle")
	EEnemyIdleState IdleState = EEnemyIdleState::Guard;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Enemy|Idle", meta = (ClampMin = "50", EditCondition = "IdleState == EEnemyIdleState::Patrol", EditConditionHides))
	float PatrolDistance = 1000.0f;

	UPROPERTY(EditAnywhere, Category = "Enemy|Idle", meta = (ClampMin = "1"))
	float PatrolSpeed = 150.0f;

	UPROPERTY(EditAnywhere, Category = "Enemy|Idle", meta = (ClampMin = "0"))
	float PatrolWaitTime = 1.0f;

	UPROPERTY(EditAnywhere, Category = "Enemy|Detection", meta = (ClampMin = "0"))
	float DetectionRadius = 1500.0f;

	UPROPERTY(EditAnywhere, Category = "Enemy|Detection", meta = (ClampMin = "0"))
	float LoseTargetRadius = 2500.0f;

	UPROPERTY(EditDefaultsOnly, Category = "Enemy|Combat", meta = (ClampMin = "0"))
	float ContactDamage = 1.0f;

	UPROPERTY(BlueprintReadOnly, Category = "Enemy")
	EEnemyState CurrentState = EEnemyState::Idle;

	UPROPERTY(BlueprintReadOnly, Category = "Enemy")
	TObjectPtr<ABasePlayer> TargetPlayer;

protected:
	virtual void BeginPlay() override;
	virtual void HandleDeath(float HealthPercent) override;
	virtual void ExitCombat() {}
	virtual bool IsCommitted() const { return false; }

	void StopMovement();
	void FaceTarget();
	void DamagePlayer();

	UFUNCTION(BlueprintImplementableEvent, Category = "Enemy")
	void OnEnemyStateChanged(EEnemyState NewState);	

private:
	FVector HomeLocation;
	FVector PatrolDestination;
	bool bHeadingHome = false;
	double WaitUntil = 0.0;

private:
	void ChangeState(EEnemyState NewState);
};
