// Fill out your copyright notice in the Description page of Project Settings.
#include "Actors/Puzzles/PuzzleKeyInteract.h"
#include "Actors/BasePlayer.h"
#include "Components/BoxComponent.h"

APuzzleKeyInteract::APuzzleKeyInteract()
{
	BoxCollision = CreateDefaultSubobject<UBoxComponent>(TEXT("BoxCollision"));
	RootComponent = BoxCollision;

	BoxCollision->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	BoxCollision->SetCollisionResponseToAllChannels(ECR_Ignore);
	BoxCollision->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
	BoxCollision->SetGenerateOverlapEvents(true);

	PuzzleInteractMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PuzzleInteractMesh"));
	PuzzleInteractMesh->SetupAttachment(RootComponent);
}

void APuzzleKeyInteract::BeginPlay()
{
	Super::BeginPlay();

	if (BoxCollision)
	{
		BoxCollision->OnComponentBeginOverlap.AddDynamic(this, &APuzzleKeyInteract::BindOverlap);
		BoxCollision->OnComponentEndOverlap.AddDynamic(this, &APuzzleKeyInteract::ResetInteractObject);
	}
}

void APuzzleKeyInteract::HandleInteract(ABasePlayer* PlayerController)
{
	if (bIsPuzzleSolved) return;

	bIsPuzzleSolved = true;
	HandlePuzzleComplete();
}

void APuzzleKeyInteract::BindOverlap(UPrimitiveComponent* OverlapComponent, AActor* OtherActor, UPrimitiveComponent* OtherComponent, int32 OtherBodyIndex, bool FromSweep, const FHitResult& Hit)
{
	if (bIsPuzzleSolved) return;

	ABasePlayer* MyPlayer = Cast<ABasePlayer>(OtherActor);
	if (MyPlayer)
	{
		MyPlayer->SetInteractObject(this, InteractText);
	}
}

void APuzzleKeyInteract::ResetInteractObject(UPrimitiveComponent* OverlapComponent, AActor* OtherActor, UPrimitiveComponent* OtherComponent, int32 OtherBodyIndex)
{
	ABasePlayer* MyPlayer = Cast<ABasePlayer>(OtherActor);
	if (MyPlayer)
	{
		MyPlayer->ResetInteractObject();
	}
}
