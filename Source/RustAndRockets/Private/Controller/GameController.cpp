// Fill out your copyright notice in the Description page of Project Settings.


#include "Controller/GameController.h"

void AGameController::BeginPlay()
{
	// Set the input mode to game only
	FInputModeGameOnly InputMode;
	InputMode.SetConsumeCaptureMouseDown(true);
	SetInputMode(InputMode);

	// Show the mouse cursor
	bShowMouseCursor = false;
}
