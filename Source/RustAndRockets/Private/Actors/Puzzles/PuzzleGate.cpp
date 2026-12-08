// Fill out your copyright notice in the Description page of Project Settings.
#include "Actors/Puzzles/PuzzleGate.h"

APuzzleGate::APuzzleGate()
{
	PuzzleGateMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PuzzleGateMesh"));
	SetRootComponent(PuzzleGateMesh);

	PuzzleDoorMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PuzzleDoorMesh"));
	PuzzleDoorMesh->SetupAttachment(PuzzleGateMesh);
}

void APuzzleGate::HandlePuzzleComplete()
{
	PuzzleDoorMesh->SetVisibility(false);
	PuzzleDoorMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	Super::HandlePuzzleComplete();
}