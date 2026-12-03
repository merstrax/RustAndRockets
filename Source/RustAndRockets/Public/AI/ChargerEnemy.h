// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "ChargerEnemy.generated.h"

class UHealthComponent;

UENUM(BlueprintType)
enum class EChargerState : uint8
{
	Idle,
	Telegraphing,
	Charging,
	Stunned
};

UCLASS()
class RUSTANDROCKETS_API AChargerEnemy : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AChargerEnemy();

	// Called every frame
	virtual void Tick(float DeltaTime) override;

	virtual void NotifyHit(UPrimitiveComponent* MyComp, 
		AActor* Other, 
		UPrimitiveComponent* OtherComp, 
		bool bSelfMoved, FVector HitLocation, 
		FVector HitNormal, FVector NormalImpulse, const FHitResult& Hit) override;

	UFUNCTION(BlueprintCallable, Category = "Charger|Combat")
	bool StartTelegraph();

	UFUNCTION(BlueprintCallable, Category = "Charger|State")
	EChargerState GetChargerState() const { return CurrentState; }

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Charger|Components")
	TObjectPtr<UHealthComponent> HealthComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Charger|Stats")
	float ChargeDamage = 35.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Charger|Stats")
	float SelfStunDamage = 15.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Charger|Stats")
	float TelegraphDuration = 1.2f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Charger|Stats")
	float MaxChargeDuration = 2.5f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Charger|Stats")
	float StunDuration = 2.5f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Charger|Stats")
	float ChargeSpeed = 1200.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Charger|Stats")
	float DefaultWalkSpeed = 250.0f;

	UPROPERTY(BlueprintReadOnly, Category = "Charger|State")
	EChargerState CurrentState = EChargerState::Idle;

	UFUNCTION(BlueprintImplementableEvent, Category = "Charger|Events")
	void BP_OnTelegraphStarted();

	UFUNCTION(BlueprintImplementableEvent, Category = "Charger|Events")
	void BP_OnChargeStarted();

	UFUNCTION(BlueprintImplementableEvent, Category = "Charger|Events")
	void BP_OnStunned(bool bHitWallOrHazard);

public:	

	FTimerHandle TelegraphTimer;
	FTimerHandle ChargeAbortTimer;
	FTimerHandle StunTimer;
	FVector ChargeDirection;

	void BeginCharge();
	void HandleImpact(AActor* HitActor, const FHitResult& Hit);
	void EnterStun(bool bHitWallOrHazard);
	void RecoverFromStun();

	UFUNCTION()
	void HandleDeath(float HealthRatio);
};
