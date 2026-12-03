// Fill out your copyright notice in the Description page of Project Settings.
#include "Controller/MenuController.h"

#include "Blueprint/UserWidget.h"

void AMenuController::BeginPlay()
{
	if (MainMenuWidgetClass)
	{
		MainMenuWidget = CreateWidget<UUserWidget>(this, MainMenuWidgetClass);
		if (MainMenuWidget)
		{
			MainMenuWidget->AddToViewport();
			FInputModeUIOnly InputMode;
			InputMode.SetWidgetToFocus(MainMenuWidget->TakeWidget());
			InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::LockAlways);

			SetInputMode(InputMode);
			bShowMouseCursor = true;
		}
	}
}
