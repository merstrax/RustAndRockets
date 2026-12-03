#include "Actors/BaseWeapon.h"
#include "Widgets/PlayerHUD.h"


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
	if (CanShoot())
	{
		FActorSpawnParameters Params;
		Params.Owner = ParentPawn;
		Params.Instigator = ParentPawn;
		Params.SpawnCollisionHandlingOverride =
			ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

		GetWorld()->SpawnActor<AActor>(ProjectilePrimaryClass, GetProjectileSource(), CalculateRotation(), Params);

		UE_LOG(LogTemp, Warning, TEXT("Weapon Fired."));

		IsActionHappening = true;

		//GetWorld()->GetTimerManager().SetTimer(ActionTimerHandle, this, &ABaseWeapon::StopAction, ActionTimer, false);
		OnPrimaryFire.Broadcast();
	}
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
		return GetActorLocation();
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
		UE_LOG(LogTemp, Warning, TEXT("Aim Acquired."));

		FVector Destination = PlayerHUD->GetAimDestination();
		FRotator Rotation = (Destination - GetProjectileSource()).Rotation();
		Rotation.Normalize();

		return Rotation;
	}

	return ParentPawn->GetBaseAimRotation();
}