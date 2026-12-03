// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Interface/TargetInterface.h"
#include "Components/HealthComponent.h"
#include "BaseCharacter.generated.h"

UCLASS(ABSTRACT)
class RUSTANDROCKETS_API ABaseCharacter : public ACharacter, public ITargetInterface
{
	GENERATED_BODY()

public:
	//Public Variables

public:
	ABaseCharacter(); // Sets default values for this character's properties

	virtual void OnConstruction(const FTransform& Transform) override;
	virtual void BeginPlay() override; // Called when the game starts or when spawned
	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

protected:
	// Protected Vairables

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	UHealthComponent* HealthComponent;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "StatusEffects|Burn")
	float BurnDamage;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "StatusEffects|Burn")
	float BurnDamageRate;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "StatusEffects|Burn")
	float BurnDuration;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "StatusEffects|Stun")
	float StunDuration;

	FTimerHandle BurnDurationTimer;
	FTimerHandle BurnTickTimer;
	FTimerHandle StunDurationTimer;

protected:
	// Protected Functions
	UFUNCTION()
	virtual void HandleDeath(float HealthPercent);

	UFUNCTION()
	virtual void HandleHit(float HealthPercent, const UDamageType* DamageType);

	void ApplyStatusEffect(const UDamageType* DamageType);
	void RemoveAllStatusEffect();

	void BurnTick();
	void RemoveBurn();

	virtual void ApplyStun();
	virtual void RemoveStun();

private:
	// Private Variables

private:
	// Private Functions

//----------------------------------------------------------------------//
// Interfaces
//----------------------------------------------------------------------//

public:
	virtual bool IsTargetable() const override;
};
