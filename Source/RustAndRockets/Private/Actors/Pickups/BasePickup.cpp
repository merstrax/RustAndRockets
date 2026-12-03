// Fill out your copyright notice in the Description page of Project Settings.


#include "Actors/Pickups/BasePickup.h"
#include "Components/BoxComponent.h"
#include "NiagaraComponent.h"
#include "Actors/BasePlayer.h"

// Sets default values
ABasePickup::ABasePickup() : Size(1.0, 1.0, 1.0)
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = false;

	BoxCollision = CreateDefaultSubobject<UBoxComponent>("BoxCollision");
	SetRootComponent(BoxCollision);
	BoxCollision->SetWorldScale3D(Size);

	PickupEffect = CreateDefaultSubobject<UNiagaraComponent>("PickupEffect");
	PickupEffect->SetCollisionProfileName("NoCollision", false);
	PickupEffect->SetRelativeScale3D(FVector(1.0f, 1.0f, 1.0f));
	PickupEffect->SetupAttachment(BoxCollision);
}

// Called when the game starts or when spawned
void ABasePickup::BeginPlay()
{
	Super::BeginPlay();
	BoxCollision->OnComponentBeginOverlap.AddDynamic(this, &ABasePickup::BindOverlap);
}

bool ABasePickup::CanPickup(AActor* OtherActor) const
{
	return Cast<ABasePlayer>(OtherActor) != nullptr;
}

void ABasePickup::PostPickup()
{
	this->Destroy();
}

void ABasePickup::BindOverlap(UPrimitiveComponent* OverlapComponent, AActor* OtherActor, UPrimitiveComponent* OtherComponent, int32 OtherBodyIndex, bool FromSweep, const FHitResult& Hit)
{
	if (CanPickup(OtherActor))
	{
		HandlePickup(OtherActor, Hit);
		PostPickup();
	}
}


