// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "MenuController.generated.h"


class UUserWidget;
/**
 * 
 */
UCLASS()
class RUSTANDROCKETS_API AMenuController : public APlayerController
{
	GENERATED_BODY()

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MainMenuController")
	TSubclassOf<UUserWidget> MainMenuWidgetClass;

protected:
	void BeginPlay() override;

private:
	UPROPERTY(VisibleAnywhere, Category = "MainMenuController")
	TObjectPtr<UUserWidget> MainMenuWidget;
};
