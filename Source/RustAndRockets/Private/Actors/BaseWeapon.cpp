#include "Actors/BaseWeapon.h"
#include "Actors/BaseProjectile.h"

#include "Widgets/PlayerHUD.h"

#include "Components/SphereComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"

// Sets default values
ABaseWeapon::ABaseWeapon()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = false;

	WeaponMesh = CreateDefaultSubobject<USkeletalMeshComponent>("WeaponMesh");
	SetRootComponent(WeaponMesh);
}

// Called when the game starts or when spawned
void ABaseWeapon::BeginPlay()
{
	Super::BeginPlay();

	AActor* ParentActor = GetParentActor();

	ParentPawn = Cast<APawn>(ParentActor);
	if (!ParentPawn)
	{
		Destroy();
		return;
	}

	const UWorld* World = GetWorld();
	if (!World)
	{
		Destroy();
		return;
	}
}

void ABaseWeapon::PrimaryFire()
{
	if (!CanShoot() || !IsValid(PlayerHUD) || !IsValid(ParentPawn))
	{
		return;
	}

	UWorld* World = GetWorld();
	if (!World || !ProjectilePrimaryClass)
	{
		return;
	}

	const FVector Start = GetProjectileSource();
	const FVector Destination = PlayerHUD->GetAimDestination();

	FActorSpawnParameters Params;
	Params.Owner = ParentPawn;
	Params.Instigator = ParentPawn;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

	ABaseProjectile* Shot = World->SpawnActor<ABaseProjectile>(ProjectilePrimaryClass, Start, (Destination - Start).Rotation(), Params);
	if (!IsValid(Shot))
	{
		return;
	}

	UProjectileMovementComponent* Motion = Shot->FindComponentByClass<UProjectileMovementComponent>();
	if (!Motion)
	{
		Shot->Destroy();
		return;
	}

	// Use the actual spawn position in case collision handling adjusted it.
	const FVector Offset = Destination - Shot->GetActorLocation();

	const float HorizontalSpeed = 1900.f;
	const float FlightTime = FMath::Max(Offset.Size2D() / HorizontalSpeed, 0.1f);

	const float GravityZ = Motion->GetGravityZ();
	FVector LaunchVelocity = Offset / FlightTime;
	LaunchVelocity.Z -= 0.5f * GravityZ * FlightTime;

	Motion->MaxSpeed = 0.f;
	Motion->Velocity = LaunchVelocity;
	Motion->UpdateComponentVelocity();

	if (Motion->bRotationFollowsVelocity)
	{
		Shot->SetActorRotation(LaunchVelocity.Rotation());
	}

	// Keep the projectile alive long enough to reach the destination.
	if (Shot->GetLifeSpan() > 0.f && Shot->GetLifeSpan() < FlightTime + 0.5f)
	{
		Shot->SetLifeSpan(FlightTime + 0.5f);
	}

	IsActionHappening = true;
	OnPrimaryFire.Broadcast();
}

void ABaseWeapon::SecondaryFire()
{
	if (CanShoot())
	{
		FActorSpawnParameters Params;
		Params.Owner = ParentPawn;
		Params.Instigator = ParentPawn;
		Params.SpawnCollisionHandlingOverride = 
			ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

		AActor* Projectile = GetWorld()->SpawnActor<AActor>(ProjectileSecondaryClass, GetProjectileSource(), CalculateRotation(), Params);

		IsActionHappening = true;

		//GetWorld()->GetTimerManager().SetTimer(ActionTimerHandle, this, &ABaseWeapon::StopAction, ActionTimer, false);
		OnSecondaryFire.Broadcast();
	}
}

void ABaseWeapon::StopAction()
{
	IsActionHappening = false;
	OnActionStopped.Broadcast();
}

void ABaseWeapon::SetPlayerHUD(UPlayerHUD* HUD)
{
	PlayerHUD = HUD;
}

bool ABaseWeapon::CanShoot() const
{
	return !IsActionHappening;
}

FVector ABaseWeapon::GetProjectileSource() const
{
	if (!WeaponMesh)
	{
		return GetActorLocation() + FVector::UpVector * 50.f;
	}
	return WeaponMesh->GetSocketLocation(MuzzleSocketName);
}

FRotator ABaseWeapon::CalculateRotation() const
{
	if (!ParentPawn) return FRotator();

	const UWorld* World = GetWorld();
	if (World == nullptr) return FRotator();

	if (PlayerHUD)
	{
		FVector Destination = PlayerHUD->GetAimDestination();
		FRotator Rotation = (Destination - GetProjectileSource()).Rotation();
		Rotation.Normalize();

		return Rotation;
	}

	return ParentPawn->GetBaseAimRotation();
}