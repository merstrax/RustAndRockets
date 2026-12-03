// Fill out your copyright notice in the Description page of Project Settings.
#include "Widgets/MainMenuWidget.h"
#include "Global/BaseGameInstance.h"

#include "Components/Button.h"

void UMainMenuWidget::NativeConstruct()
{
	UBaseGameInstance* GameInstance = Cast<UBaseGameInstance>(GetGameInstance());
	if (GameInstance)
	{
		StartGameButton->OnClicked.AddDynamic(GameInstance, &UBaseGameInstance::LoadFirstLevel);
		QuitGameButton->OnClicked.AddDynamic(GameInstance, &UBaseGameInstance::QuitTheGame);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("You have the wrong game instance in the project settings"));
	}
}
