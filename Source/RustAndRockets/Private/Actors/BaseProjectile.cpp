// Fill out your copyright notice in the Description page of Project Settings.
#include "Actors/BaseProjectile.h"
#include "Components/DamageComponent.h"

#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "NiagaraComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "GameFramework/DamageType.h"
#include "Engine/DamageEvents.h"
#include <Actors/BaseCharacter.h>

// Sets default values
ABaseProjectile::ABaseProjectile() : Size(1.0f, 1.0f, 1.0f)
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = false;

	SphereCollision = CreateDefaultSubobject<USphereComponent>("SphereCollision");
	SetRootComponent(SphereCollision);
	SphereCollision->SetWorldScale3D(Size);

	SphereMesh = CreateDefaultSubobject<UStaticMeshComponent>("SphereMesh");
	SphereMesh->SetCollisionProfileName("NoCollision");
	SphereMesh->SetRelativeScale3D(FVector(0.6f, 0.6f, 0.6f));
	SphereMesh->SetupAttachment(SphereCollision);

	SphereCollision->OnComponentHit.AddDynamic(this, &ABaseProjectile::HandleHit);

	ProjectileMovement = CreateDefaultSubobject<UProjectileMovementComponent>("ProjectileMovement");
	ProjectileMovement->InitialSpeed = 1900;
	ProjectileMovement->MaxSpeed = 1900;
	ProjectileMovement->ProjectileGravityScale = 0.5f;
	ProjectileMovement->bShouldBounce = true;
	ProjectileMovement->OnProjectileBounce.AddDynamic(this, &ABaseProjectile::HandleBounce);

	DamageComponent = CreateDefaultSubobject<UDamageComponent>(TEXT("DamageComponent"));

	ParticleSystem = CreateDefaultSubobject<UNiagaraComponent>(TEXT("ParticleSystem"));
	ParticleSystem->SetupAttachment(SphereCollision);
}

// Called when the game starts or when spawned
void ABaseProjectile::BeginPlay()
{
	Super::BeginPlay();
	
	SphereCollision->OnComponentBeginOverlap.AddDynamic(this, &ABaseProjectile::HandleOverlap);

	GetWorld()->GetTimerManager().SetTimer(DestroyTimerHandle, [this]() { this->Destroy(); }, DestroyTime, false); //Destroy the projectile after DestroyTime seconds
}

void ABaseProjectile::HandleHit(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
	// Apply Physics Interactions Here
	// Apply damage
	if (OtherActor && OtherActor != GetOwner())
	{
		ABaseCharacter* Character = Cast<ABaseCharacter>(OtherActor);
		if (Character) 
		{
			DamageComponent->DealDamage(OtherActor);
			GetWorld()->GetTimerManager().ClearTimer(DestroyTimerHandle);
			Destroy();
		}
	}
}

void ABaseProjectile::HandleOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	// Apply Overlap Interactions Here
	
	// Apply damage
	if(OtherActor && OtherActor != GetOwner())
	{
		DamageComponent->DealDamage(OtherActor);
		GetWorld()->GetTimerManager().ClearTimer(DestroyTimerHandle);
		Destroy();
	}
}

void ABaseProjectile::HandleBounce(const FHitResult& ImpactResult, const FVector& ImpactVelocity)
{
	CurrentBounces++;
	if(CurrentBounces > MaxBounces)
	{
		GetWorld()->GetTimerManager().ClearTimer(DestroyTimerHandle);
		Destroy();
	}
}
