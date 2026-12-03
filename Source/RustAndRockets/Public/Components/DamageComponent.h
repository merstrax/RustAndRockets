// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "DamageComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class RUSTANDROCKETS_API UDamageComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UDamageComponent();

	UFUNCTION(BlueprintCallable)
	void DealDamage(AActor* Actor);

	UFUNCTION(BlueprintCallable)
	void StartDamage(AActor* Actor);

	UFUNCTION(BlueprintCallable)
	void EndDamage(AActor* Actor);

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	float Damage;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UDamageType> DamageType;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	float DamageRate;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TMap<AActor*, FTimerHandle> TargetTimers;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

		
};
