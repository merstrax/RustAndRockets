// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "PlayerAnimInstance.generated.h"


DECLARE_DYNAMIC_MULTICAST_DELEGATE(FAnimEventType);

class UAnimSequenceBase;

UCLASS()
class RUSTANDROCKETS_API UPlayerAnimInstance : public UAnimInstance
{
	GENERATED_BODY()
	
public:
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = Events)
	FAnimEventType OnActionEnded;

	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = Events)
	FAnimEventType OnDeathEnded;

public:
	UFUNCTION(BlueprintCallable)
	void FirePrimaryAnimation();

	UFUNCTION(BlueprintCallable)
	void FireSecondaryAnimation();

	UFUNCTION(BlueprintCallable)
	void HitAnimation();

	UFUNCTION(BlueprintCallable)
	void FinishAction();

protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	FName ActionSlotName = TEXT("Default");

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UAnimSequenceBase> PrimaryFireAsset;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UAnimSequenceBase> SecondaryFireAsset;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	bool DebugHit;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UAnimSequenceBase> HitAsset;
};
