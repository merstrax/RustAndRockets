// Fill out your copyright notice in the Description page of Project Settings.
#include "Actors/Interactable/BaseInteractable.h"
#include "Components/BoxComponent.h"
#include "Actors/BasePlayer.h"

// Sets default values
ABaseInteractable::ABaseInteractable()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = false;

	BoxCollision = CreateDefaultSubobject<UBoxComponent>(TEXT("BoxCollision"));
	RootComponent = BoxCollision;
}

void ABaseInteractable::DoInteract(ABasePlayer* PlayerController)
{
	if (CanInteract(PlayerController))
	{
		HandleInteract(PlayerController);
	}
}

// Called when the game starts or when spawned
void ABaseInteractable::BeginPlay()
{
	Super::BeginPlay();

	if (BoxCollision)
	{
		BoxCollision->OnComponentBeginOverlap.AddDynamic(this, &ABaseInteractable::BindOverlap);
		BoxCollision->OnComponentEndOverlap.AddDynamic(this, &ABaseInteractable::ResetInteractObject);
	}
}

bool ABaseInteractable::CanInteract(AActor* OtherActor) const
{
	return true;
}

void ABaseInteractable::BindOverlap(UPrimitiveComponent* OverlapComponent, AActor* OtherActor, UPrimitiveComponent* OtherComponent, int32 OtherBodyIndex, bool FromSweep, const FHitResult& Hit)
{
	ABasePlayer* MyPlayer = Cast<ABasePlayer>(OtherActor);
	if (MyPlayer)
	{
		MyPlayer->SetInteractObject(this, InteractText);
	}
}

void ABaseInteractable::ResetInteractObject(UPrimitiveComponent* OverlapComponent, AActor* OtherActor, UPrimitiveComponent* OtherComponent, int32 OtherBodyIndex)
{
	ABasePlayer* MyPlayer = Cast<ABasePlayer>(OtherActor);
	if (MyPlayer)
	{
		MyPlayer->ResetInteractObject();
	}
}