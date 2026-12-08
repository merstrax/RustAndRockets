// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Actors/BaseCharacter.h"
#include "BasePlayer.generated.h"

class UPlayerHUD;
class ABaseWeapon;
class UPlayerController;
class UPlayerAnimInstance;
class UBaseGameInstance;
class IInteractInterface;
class UCharacterMovementComponent;
class USpringArmComponent;
class UCameraComponent;
class UChildActorComponent;
class UInputMappingContext;
class UInputAction;
enum class EHardwareDevicePrimaryType : uint8;

/**
 * 
 */
UCLASS()
class RUSTANDROCKETS_API ABasePlayer : public ABaseCharacter
{
	GENERATED_BODY()

public:
	//Public Variables

public:
	ABasePlayer();

	virtual void BeginPlay() override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	virtual void OnConstruction(const FTransform& Transform) override;

	//JetPack Utility Functions
	UFUNCTION(BlueprintPure, Category = "Character|Jetpack")
	bool HasJetPackFuel() const { return JetPackFuelCurrent > 0.0f; };

	UFUNCTION(BlueprintPure, Category = "Character|Jetpack")
	int32 IsJetPackMinMax() const { return FMath::IsNearlyEqual(JetPackFuelCurrent, 1.0f) ? 1 : FMath::CeilToInt(JetPackFuelCurrent - 1.0f); } //return 1 for max fuel, -1 for no fuel and 0 for inbetween

	UFUNCTION(BlueprintCallable, Category = "Character|Jetpack")
	void ReplinishJetPackFuel(float amount = 1.0f); //amount is percentage, defaults to 100%

	//AirBlast Utility Functions
	UFUNCTION(BlueprintPure, Category = "Character|AirBurst")
	bool HasAirBlastCharge() const { return AirBurstChargesCurrent >= 1.0f; }

	UFUNCTION(BlueprintCallable, Category = "Character|AirBurst")
	void ReplinishAirBlastCharge(float amount = 1.0f, bool overflow = false); //amount is percentage, overflow will push remaing percentage to next charge

	UFUNCTION(BlueprintCallable, Category = "Character|AirBurst")
	void ReplinishAllAirBlastCharge(); //amount is percentage, overflow will push remaing percentage to next charge

	//Health wrapper Functions
	UFUNCTION(BlueprintCallable, Category = "Character|Resources")
	void ReplinishHealth(int32 Amount); //Replinishes all charges to max, if set true also resets health

	UFUNCTION(BlueprintCallable, Category = "Character|Resources")
	void ReplinishAllResources(bool AndHealth = false); //Replinishes all charges to max, if set true also resets health

	UFUNCTION()
	void DoLevelComplete();

	UFUNCTION()
	void SetInteractObject(TScriptInterface<IInteractInterface> InteractableActor, const FText InteractText);

	UFUNCTION()
	void ResetInteractObject();

	UFUNCTION()
	void ChangeLevel(FName LevelName, FVector SpawnLocation, FRotator SpawnRotation, bool bShowLevelStats);

	UFUNCTION()
	void SetCheckpoint(FVector Location);

protected:
	// Protected Vairables
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<USpringArmComponent> SpringArm;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UCameraComponent> Camera;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Character|Targeting")
	float CameraPitchMax = 5.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Character|Targeting")
	float CameraPitchMin = -80.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Character|Player")
	TSubclassOf<UPlayerHUD> PlayerHUDClass;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Character|Player")
	TObjectPtr<UPlayerHUD> PlayerHUD;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Character|Player")
	TSubclassOf<ABaseWeapon> WeaponClass;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UInputMappingContext> InputMappingContext;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UInputAction> ActionLook;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UInputAction> ActionLookController;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UInputAction> ActionMove;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UInputAction> ActionGunPrimary;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UInputAction> ActionGunSecondary;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UInputAction> ActionInteract;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UInputAction> ActionJetPack;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UInputAction> ActionJump;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UInputAction> ActionPauseMenu;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UInputAction> ActionSideChat;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UInputAction> ActionTarget;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UInputAction> ActionTargetClear;


	//Jet Pack Variables
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Character|JetPack")
	float JetPackFuelMax = 1.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Character|JetPack")
	float JetPackConsumeTickRate = 5.0f; // How often timer ticks per second, used to give fluid fuel usage

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Character|JetPack")
	float JetPackConsumePerTick = 0.10f; // How Much fuel per second to consume

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Character|JetPack")
	float JetPackReplinishTimer = 2.0f; // How long after using JetPack action before replenish starts

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Character|JetPack")
	float JetPackRefuelTickRate = 5.0f; // How often timer ticks, used to give fluid fuel refill

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Character|JetPack")
	float JetPackRefuelPerTick = 0.05f; // Percentage of total fuel recovered per timer tick

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Character|JetPack")
	float JetPackRefuelGroundMultiplier = 2.0f; // If grounded refuel amount is multiplied by this

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Character|JetPack")
	float JetPackImpulsePerTick = 200.0f; // Impulse added per tick, used to give fluid thrust instead of a single large impulse

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Character|JetPack")
	float JetPackMaxVerticalSpeed = 600.0f; // Max vertical speed that can be achieved with JetPack, used to prevent infinite vertical speed

	//Air Burst Variables
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Character|AirBurst")
	float AirBurstChargesMax = 2.0f; // Maximum number of air burst charges

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Character|AirBurst")
	float AirBurstVerticalSpeed = 600.0f; // Vertical speed achieved during an air burst jump

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Character|AirBurst")
	float AirBurstReplinishPerTick = 0.25f; // Gain 25% of a charge per second

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Character|AirBurst")
	float AirBurstReplinishFlightMultiplier = 2.0f; // If InAir replinish amount multiplier


	//Cooldowns
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Character|Weapon")
	float GunFireballCooldown = 2.0f; // How long to fire inbetween shots

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Character|Weapon")
	float GunAirBurstCooldown = 2.0f; // How long to fire inbetween shots


	//Targeting
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Character|Targeting")
	float TargetSnapInterpSpeed = 8.0f; // How quickly camera re-centers on target when not fighting player input

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Character|Targeting")
	float TargetedLookSensitivity = 1.0f; // Sensitivity multiplier for look input while a target is locked

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Character|Targeting")
	float TargetAcquireDistance = 2500.0f; // How far away can target be acquired

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Character|Targeting")
	float TargetConeAngleDegrees = 45.0f; // Degrees for the cone

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Character|Targeting")
	float TargetBreakDelta = 60.0f; // Moving camera this many degrees in a short period breaks targeting

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Character|Targeting")
	float TargetGraceTimerDelta = 0.1f; // How long to wait before breaking target after moving camera beyond TargetBreakDelta

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Character|Targeting")
	float TargetTrackingUpdateInterval = 0.05f;

protected:
	// Protected Functions
	UFUNCTION()
	void HandleActionLook(const FInputActionValue& Value);

	UFUNCTION()
	void HandleActionLookController(const FInputActionValue& Value);

	UFUNCTION()
	void HandleActionMove(const FInputActionValue& Value);

	UFUNCTION()
	void HandleCharacterMovementUpdated(float DeltaSeconds, FVector OldLocation, FVector OldVelocity);

	UFUNCTION()
	void HandleActionGunPrimary(const FInputActionValue& Value);

	UFUNCTION()
	void HandleActionGunSecondary(const FInputActionValue& Value);

	UFUNCTION()
	void HandleActionInteract(const FInputActionValue& Value);

	UFUNCTION()
	void HandleActionJetPack(const FInputActionValue& Value);

	UFUNCTION()
	void HandleActionJump(const FInputActionValue& Value);
	
	UFUNCTION()
	void HandleActionPauseMenu(const FInputActionValue& Value);
	
	UFUNCTION()
	void HandleActionSideChat(const FInputActionValue& Value);

	UFUNCTION()
	void HandleActionTarget(const FInputActionValue& Value);

	UFUNCTION()
	void HandleActionTargetClear(const FInputActionValue& Value);

	UFUNCTION()
	void HandleInputDeviceChanged(const FPlatformUserId UserId, const FInputDeviceId DeviceId);

	virtual void FellOutOfWorld(const class UDamageType& dmgType) override;

	virtual void HandleHit(float HealthPercent, const UDamageType* DamageType) override;
	virtual void HandleDeath(float HealthPercent) override;

	virtual void ApplyStun() override;
	virtual void RemoveStun() override;
private:
	// Private Variables
	TObjectPtr<APlayerController> PlayerController;
	TObjectPtr<UCharacterMovementComponent> CharacterMovement;

	TObjectPtr<UPlayerAnimInstance> PlayerAnimInstance;

	TObjectPtr<UChildActorComponent> ChildActor;
	TObjectPtr<ABaseWeapon> Weapon;

	//JetPack Variables
	UPROPERTY(VisibleAnywhere, Category = "Character|JetPack")
	float JetPackFuelCurrent = 0.0f;

	FTimerHandle JetPackReplinishStartTimerHandle; //How long to start refuel process
	FTimerHandle JetPackConsumeTimerHandle; //Tick to consume fuel, separate from Replinish so it can be stopped and started without affecting the Replinish timer
	FTimerHandle JetPackReplinishTimerHandle; //Tick to handle Replinish Fuel, separate from Consume so it can be stopped and started without affecting the Consume timer

	//AirBurst Variables
	UPROPERTY(VisibleAnywhere, Category = "Character|AirBurst")
	float AirBurstChargesCurrent = 0.0f;

	FTimerHandle AirBurstTimerHandle; //Ticks to handle AirBurst Recharge
	
	//Gun Variables
	UPROPERTY(VisibleAnywhere, Category = "Character|Weapon")
	bool IsGunActionReady = true; // Set and Unset whenever animations are playing

	UPROPERTY(VisibleAnywhere, Category = "Character|Weapon")
	bool IsFireBallReady = true; // Set false when fired and true after cooldown

	UPROPERTY(VisibleAnywhere, Category = "Character|Weapon")
	bool IsAirBlastReady = true; // Set false when fired and true after cooldown

	FTimerHandle GunFireballTimerHandle;
	FTimerHandle GunAirblastTimerHandle;
	
	UPROPERTY(VisibleAnywhere, Category = "Character|Targeting")
	TWeakObjectPtr<AActor> SelectedTarget;

	float TargetGraceTimeValue = 0.0f;
	FTimerHandle TargetTrackTimerHandle;

	UPROPERTY(VisibleAnywhere, Category = "Character|Utility")
	TObjectPtr<UBaseGameInstance> MyGameInstance;

	EHardwareDevicePrimaryType CurrentInputDeviceType;

	UPROPERTY(VisibleAnywhere, Category = "Character|Interact")
	TScriptInterface<IInteractInterface> SelectedInteractable;

	FName CurrentLevelName;

	UPROPERTY(VisibleAnywhere, Category = "Character|JetPack")
	FVector CheckpointLocation = FVector::ZeroVector;

private:
	// Private Functions
	void ModifyJetPackFuel(float Amount); //used to add and remove JetPack Fuel

	void ModifyAirBlastCharge(float Amount, bool Overflow = false); //used to add and remove AirBlast Charges

	bool CanShoot() const { return IsGunActionReady && (IsFireBallReady || IsAirBlastReady); }
	bool CanShootFireBall() const { return IsFireBallReady; }
	bool CanShootAirBlast() const { return IsAirBlastReady && AirBurstChargesCurrent > 1.0f; }

	bool CanFly() const;
	bool CanDoubleJump() const;

	TArray<FKey> GetKeysForInputAction(const UInputAction* InputAction) const;
	bool IsUsingGamepad() const;

	void JetPackFuelConsumeTick();
	void JetPackFuelConsumeStop();

	void JetPackFuelReplinishStart();
	void JetPackFuelReplinishTick();
	void JetPackFuelReplinishStop();

	void AirBlastReplinishTick();

	AActor* GetBestZTarget(ECollisionChannel TraceChannel);
	void UpdateTargetCamera(float Yaw = 0.0f, float Pitch = 0.0f);
	void TrackAcquiredTarget();
	void SetTarget(AActor* NewTarget);
	void ClearTarget();

//----------------------------------------------------------------------//
// Interfaces
//----------------------------------------------------------------------//
};
