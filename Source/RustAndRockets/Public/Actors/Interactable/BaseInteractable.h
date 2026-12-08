// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Interface/InteractInterface.h"
#include "BaseInteractable.generated.h"

class UBoxComponent;
class ABasePlayer;

UCLASS(ABSTRACT)
class RUSTANDROCKETS_API ABaseInteractable : public AActor, public IInteractInterface
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ABaseInteractable();

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UBoxComponent> BoxCollision;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Interact")
	FText InteractText;

	virtual void BeginPlay() override;

	virtual bool CanInteract(AActor* OtherActor) const override;

	virtual void HandleInteract(ABasePlayer* PlayerController) override {}

private:
	UFUNCTION()
	virtual void BindOverlap(UPrimitiveComponent* OverlapComponent, AActor* OtherActor, UPrimitiveComponent* OtherComponent, int32 OtherBodyIndex, bool FromSweep, const FHitResult& Hit);

	UFUNCTION()
	virtual void ResetInteractObject(UPrimitiveComponent* OverlapComponent, AActor* OtherActor, UPrimitiveComponent* OtherComponent, int32 OtherBodyIndex);
};
