// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Actors/BaseCharacter.h"
#include "ThwackerEnemy.generated.h"

class UHealthComponent;

UCLASS()
class RUSTANDROCKETS_API AThwackerEnemy : public ABaseCharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AThwackerEnemy();

	UFUNCTION(BlueprintCallable, Category = "Thwacker|Combat")
	bool StartAttack();

	UFUNCTION(BlueprintPure, Category = "Thwacker|Combat")
	bool IsAttacking() const { return bIsAttacking; }

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Thwacker|Combat")
	float AttackDamage = 20.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Thwacker|Combat")
	float AttackRange = 150.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Thwacker|Combat")
	float AttackWindup = 0.35f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Thwacker|Combat")
	float AttackCooldown = 1.5f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Thwacker|Animation")
	TObjectPtr<UAnimMontage> AttackMontage = nullptr;

	UFUNCTION(BlueprintImplementableEvent, Category = "Thwacker|Events")
	void BP_OnAttackStarted();

	UFUNCTION()
	void HandleEnemyHurt(float HealthRatio, const UDamageType* DamageType);

	 UFUNCTION()
	 void HandleEnemyDeath(float HealthRatio);

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;


private:
	FTimerHandle AttackHitTimer;
	FTimerHandle AttackCooldownTimer;

	bool bIsAttacking = false;

	void PerformAttackHit();
	void FinishAttack();
};
