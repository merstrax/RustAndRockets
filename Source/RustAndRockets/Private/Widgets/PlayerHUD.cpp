// Fill out your copyright notice in the Description page of Project Settings.
#include "Widgets/PlayerHUD.h"
#include "Widgets/ResourceFrameWidget.h"
#include "Widgets/LevelStatsWidget.h"

#include "Blueprint/WidgetLayoutLibrary.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "Components/HorizontalBox.h"
#include "GameFramework/Actor.h"
#include "GameFramework/PlayerController.h"
#include "EnhancedInputSubsystems.h"
#include "InputAction.h"
#include <Blueprint/SlateBlueprintLibrary.h>


void UPlayerHUD::NativeConstruct()
{
	Super::NativeConstruct();

	ObjectQueryParams.AddObjectTypesToQuery(ECC_Pawn);
	ObjectQueryParams.AddObjectTypesToQuery(ECC_WorldDynamic);
	if (APlayerController* PC = GetOwningPlayer())
	{
		if (APawn* OwningPawn = PC->GetPawn()) ActorsToIgnore.Add(OwningPawn);
	}

	if (TargetIndicator)
	{
		TargetIndicator->SetVisibility(ESlateVisibility::Collapsed);
	}
}

void UPlayerHUD::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	UpdateTargetIndicator();
	UpdateCrossHair();
}

void UPlayerHUD::UpdateTargetIndicator()
{
	if (!TargetIndicator)
	{
		return;
	}

	AActor* TargetActor = IndicatorTarget.Get();
	APlayerController* OwningController = GetOwningPlayer();
	UCanvasPanelSlot* IndicatorSlot = Cast<UCanvasPanelSlot>(TargetIndicator->Slot);

	if (!IsValid(TargetActor) || !OwningController || !IndicatorSlot)
	{
		TargetIndicator->SetVisibility(ESlateVisibility::Collapsed);
		return;
	}

	FVector2D ScreenPosition;
	const FVector WorldPosition = TargetActor->GetActorLocation() + TargetIndicatorOffset;

	if (!UWidgetLayoutLibrary::ProjectWorldLocationToWidgetPosition(
		OwningController,
		WorldPosition,
		ScreenPosition,
		true))
	{
		TargetIndicator->SetVisibility(ESlateVisibility::Collapsed);
		return;
	}

	IndicatorSlot->SetPosition(ScreenPosition);
	TargetIndicator->SetVisibility(ESlateVisibility::HitTestInvisible);
	EndPoint = WorldPosition;
}

void UPlayerHUD::UpdateCrossHair()
{
	if (!CrossHair) return;

	if(IndicatorTarget.IsValid())
	{
		CrossHair->SetVisibility(ESlateVisibility::Collapsed);
		return;
	}
	else
	{
		CrossHair->SetVisibility(ESlateVisibility::HitTestInvisible);
	}

	APlayerController* PlayerController = GetOwningPlayer();
	if (!PlayerController) { return; }

	const FGeometry CrossHairGeometry = CrossHair->GetCachedGeometry();
	const FVector2D LocalCrossHairCenter = CrossHairGeometry.GetAbsoluteSize() * 0.5f;

	FVector2D CrossHairScreenPosition;
	FVector2D CrossHairViewportPosition;
	USlateBlueprintLibrary::LocalToViewport(PlayerController, CrossHairGeometry, LocalCrossHairCenter, CrossHairScreenPosition, CrossHairViewportPosition);

	FVector CrossHairWorldPosition;
	FVector CrossHairWorldDirection;
	PlayerController->DeprojectScreenPositionToWorld(CrossHairScreenPosition.X, CrossHairScreenPosition.Y, CrossHairWorldPosition, CrossHairWorldDirection);

	FVector CrossHairEnd = CrossHairWorldPosition + (CrossHairWorldDirection * 10000.0f);

	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActors(ActorsToIgnore);

	FHitResult Hit;
	const bool bHit = GetWorld()->LineTraceSingleByObjectType(Hit, CrossHairWorldPosition, CrossHairEnd, ObjectQueryParams, QueryParams);

	if (bHit)
	{
		EndPoint = Hit.ImpactPoint;
	}
	else
	{
		EndPoint = CrossHairEnd;
	}
}

void UPlayerHUD::SetTargetActor(AActor* TargetActor)
{
	IndicatorTarget = TargetActor;

	// Hide until the next tick projects the new target successfully.
	if (TargetIndicator)
	{
		TargetIndicator->SetVisibility(ESlateVisibility::Collapsed);
	}
}

FVector UPlayerHUD::GetAimDestination()
{
	if(IndicatorTarget.IsValid())
	{
		return IndicatorTarget->GetActorLocation();
	}

	return EndPoint;
}

void UPlayerHUD::SetFuelBarPercent(float Percent)
{
	if (ResourceFrame)
	{
		ResourceFrame->SetFuelBarPercent(Percent);
	}
}

void UPlayerHUD::SetAirChargeCount(int32 Count)
{
	if (ResourceFrame)
	{
		ResourceFrame->SetAirChargeCount(Count);
	}
}

void UPlayerHUD::SetHealthBar(int32 Count)
{
	if (ResourceFrame)
	{
		ResourceFrame->SetHealthBar(Count);
	}
}

void UPlayerHUD::SetLevelMode(bool bIsOverworld, int32 PartsMinor, int32 PartsMajor)
{
	if (bIsOverworld)
	{
		SetPartsOverworld(PartsMinor, PartsMajor);
	}
	else
	{
		SetPartsCurrent(0, PartsMajor, 0);
	}

	if (ResourceFrame)
	{
		ResourceFrame->SetDisabledTextVisibility(bIsOverworld);
	}

	if (PartsValueUnique)
	{
		PartsValueUnique->SetVisibility(bIsOverworld ? ESlateVisibility::Collapsed : ESlateVisibility::HitTestInvisible);
	}
}

void UPlayerHUD::SetInteractText(const FText& Text, FKey Key)
{
	if (InteractText)
	{
		InteractContainer->SetVisibility(Text.IsEmpty() ? ESlateVisibility::Collapsed : ESlateVisibility::HitTestInvisible);
		InteractText->SetText(Text);

		if (InteractKeyImage)
		{
			UTexture* KeyTexture = KeyTextures.Contains(Key) ? KeyTextures[Key] : nullptr;
			InteractKeyImage->SetBrushFromTexture(Cast<UTexture2D>(KeyTexture));
		}
	}
}

void UPlayerHUD::ShowStatsFrame()
{
	LevelStatsFrame->SetupLevelStats();
	LevelStatsFrame->SetVisibility(ESlateVisibility::Visible);
}

void UPlayerHUD::SetPartsOverworld(int32 SpareParts, int32 GoldenParts)
{
	if (PartsValueMinor)
	{
		PartsValueMinor->SetText(FText::AsNumber(SpareParts));
	}
	if (PartsValueMajor)
	{
		PartsValueMajor->SetText(FText::AsNumber(GoldenParts));
	}
}

void UPlayerHUD::SetPartsCurrent(int32 SpareParts, int32 SparePartsBest, int32 SparePartsNew)
{
	if (PartsValueMinor)
	{
		PartsValueMinor->SetText(FText::AsNumber(SpareParts));
	}
	if (PartsValueMajor)
	{
		PartsValueMajor->SetText(FText::AsNumber(SparePartsBest));
	}
	if (PartsValueUnique)
	{
		PartsValueUnique->SetText(FText::AsNumber(SparePartsNew));
	}
}