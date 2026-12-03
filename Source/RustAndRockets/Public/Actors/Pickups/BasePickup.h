// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BasePickup.generated.h"

UCLASS(ABSTRACT)
class RUSTANDROCKETS_API ABasePickup : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ABasePickup();

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	class UBoxComponent* BoxCollision;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	class UNiagaraComponent* PickupEffect;

	UPROPERTY(BlueprintReadOnly)
	FVector Size;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UFUNCTION(BlueprintPure)
	virtual bool CanPickup(AActor* OtherActor) const;

	UFUNCTION()
	virtual void HandlePickup(AActor* OtherActor, const FHitResult& Hit) {};

	UFUNCTION()
	virtual void PostPickup();

private:
	UFUNCTION()
	void BindOverlap(UPrimitiveComponent* OverlapComponent, AActor* OtherActor, UPrimitiveComponent* OtherComponent, int32 OtherBodyIndex, bool FromSweep, const FHitResult& Hit);

};
