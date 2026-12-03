#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BaseWeapon.generated.h"

class UPlayerHUD;
class USkeletalMeshComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FWeaponActionType);

UCLASS()
class RUSTANDROCKETS_API ABaseWeapon : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ABaseWeapon();

public:
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = Events)
	FWeaponActionType OnPrimaryFire;

	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = Events)
	FWeaponActionType OnSecondaryFire;

	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = Events)
	FWeaponActionType OnActionStopped;

public:
	UFUNCTION(BlueprintCallable, Category = "Weapon")
	virtual void PrimaryFire();

	UFUNCTION(BlueprintCallable, Category = "Weapon")
	virtual void SecondaryFire();

	UFUNCTION(BlueprintCallable, Category = "Weapon")
	virtual void StopAction();

	UFUNCTION(BlueprintCallable, Category = "Weapon")
	virtual void SetPlayerHUD(UPlayerHUD* HUD);

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapon")
	TObjectPtr<USkeletalMeshComponent> WeaponMesh;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon")
	FName MuzzleSocketName = FName(TEXT("MuzzleFlashSocket"));

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon")
	TSubclassOf<AActor> ProjectilePrimaryClass;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon")
	TSubclassOf<AActor> ProjectileSecondaryClass;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

private:	
	UPROPERTY(VisibleAnywhere, Category = "Weapon")
	APawn* ParentPawn;

	UPROPERTY(VisibleAnywhere, Category = "Weapon")
	bool IsActionHappening = false;
	
	UPROPERTY(VisibleAnywhere, Category = "Weapon")
	UPlayerHUD* PlayerHUD;

private:
	bool CanShoot() const;
	FVector GetProjectileSource() const;
	FRotator CalculateRotation() const;
};
