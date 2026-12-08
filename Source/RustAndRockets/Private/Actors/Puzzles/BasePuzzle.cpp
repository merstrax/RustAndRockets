// Fill out your copyright notice in the Description page of Project Settings.


#include "Actors/Puzzles/BasePuzzle.h"
#include "Kismet/GameplayStatics.h"

// Sets default values
ABasePuzzle::ABasePuzzle()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = false;
}

// Called when the game starts or when spawned
void ABasePuzzle::BeginPlay()
{
	Super::BeginPlay();
	
    TArray<AActor*> FoundActors;
    TSubclassOf<AActor> ClassToFind = ABasePuzzle::StaticClass();
    UGameplayStatics::GetAllActorsOfClass(GetWorld(), ClassToFind, FoundActors);

    if (PuzzleID != 0)
    {
        for (AActor* Actor : FoundActors)
        {
            ABasePuzzle* MyActor = Cast<ABasePuzzle>(Actor);
            if (MyActor)
            {
                if (MyActor->KeyID == this->PuzzleID)
                {
                    ChildrenPuzzleActors.Add(MyActor);
                    MyActor->OnPuzzleComplete.AddDynamic(this, &ABasePuzzle::HandleChildPuzzleComplete);
                }
            }
        }
    }
}

void ABasePuzzle::HandlePuzzleComplete()
{
    OnPuzzleComplete.Broadcast();
}

void ABasePuzzle::HandleChildPuzzleComplete()
{
	if(IsPuzzleSolved())
    {
        HandlePuzzleComplete();
	}
}

bool ABasePuzzle::IsPuzzleSolved()
{
    if (bIsPuzzleSolved) return true;

    for(AActor* ChildPuzzle : ChildrenPuzzleActors)
    {
        ABasePuzzle* Puzzle = Cast<ABasePuzzle>(ChildPuzzle);
        if(Puzzle && !Puzzle->bIsPuzzleSolved)
        {
            return false;
        }
	}

    bIsPuzzleSolved = true;
	return bIsPuzzleSolved;
}
