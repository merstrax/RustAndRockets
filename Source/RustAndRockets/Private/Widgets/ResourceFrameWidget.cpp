// Fill out your copyright notice in the Description page of Project Settings.
#include "Widgets/ResourceFrameWidget.h"
#include "Components/ProgressBar.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"

void UResourceFrameWidget::SetFuelBarPercent(float Percent)
{
	FuelBar->SetPercent(Percent);
}

void UResourceFrameWidget::SetAirChargeCount(int32 Count)
{
	if (AirChargeImage_1)
	{
		AirChargeImage_1->SetVisibility(Count >= 1 ? ESlateVisibility::Visible : ESlateVisibility::Hidden);
	}
	if (AirChargeImage_2)
	{
		AirChargeImage_2->SetVisibility(Count >= 2 ? ESlateVisibility::Visible : ESlateVisibility::Hidden);
	}
}

void UResourceFrameWidget::SetHealthBar(int32 Count)
{
	for (int32 Index = 0; Index < HealthBarImages.Num(); ++Index)
	{
		if (HealthBarImages[Index])
		{
			HealthBarImages[Index]->SetVisibility(Index < Count ? ESlateVisibility::Visible : ESlateVisibility::Hidden);
		}
	}
}

void UResourceFrameWidget::SetDisabledTextVisibility(bool bIsVisible)
{
	DisabledText->SetVisibility(bIsVisible ? ESlateVisibility::Visible : ESlateVisibility::Hidden);
}

void UResourceFrameWidget::NativeConstruct()
{
	Super::NativeConstruct();
	HealthBarImages.Add(HealthBarImage_1);
	HealthBarImages.Add(HealthBarImage_2);
	HealthBarImages.Add(HealthBarImage_3);
	HealthBarImages.Add(HealthBarImage_4);
	HealthBarImages.Add(HealthBarImage_5);
	HealthBarImages.Add(HealthBarImage_6);
}
