// Fill out your copyright notice in the Description page of Project Settings.
#include "Anims/PlayerAnimInstance.h"
#include "KismetAnimationLibrary.h"

void UPlayerAnimInstance::FirePrimaryAnimation()
{
	if (PrimaryFireAsset)
	{
		PlaySlotAnimationAsDynamicMontage(PrimaryFireAsset, ActionSlotName);
	}
}

void UPlayerAnimInstance::FireSecondaryAnimation()
{
	if (SecondaryFireAsset)
	{
		PlaySlotAnimationAsDynamicMontage(SecondaryFireAsset, ActionSlotName);
	}
}

void UPlayerAnimInstance::HitAnimation()
{
}

void UPlayerAnimInstance::FinishAction()
{
	OnActionEnded.Broadcast();
}