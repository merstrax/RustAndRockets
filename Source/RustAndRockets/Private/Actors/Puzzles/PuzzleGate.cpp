// Fill out your copyright notice in the Description page of Project Settings.
#include "Actors/Puzzles/PuzzleGate.h"

void APuzzleGate::HandlePuzzleComplete()
{
	PuzzleDoorMesh->SetVisibility(false);
	PuzzleDoorMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	Super::HandlePuzzleComplete();
}