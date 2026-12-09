// Fill out your copyright notice in the Description page of Project Settings.
#include "Actors/BasePlayer.h"

#include "Actors/BaseWeapon.h"
#include "Global/BaseGameInstance.h"
#include "Global/BaseGameMode.h"
#include "Misc/DateTime.h"
#include "Widgets/PlayerHUD.h"
#include "Anims/PlayerAnimInstance.h"

#include "Actors/Interactable/BaseInteractable.h"
#include "Interface/InteractInterface.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/InputDeviceSubsystem.h"
#include "Camera/CameraComponent.h"
#include "Kismet/KismetSystemLibrary.h"

#include "Engine/OverlapResult.h"
#include "CollisionQueryParams.h"
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"
#include "UserSettings/CameraUserSettings.h"

#include "../RustAndRockets.h"


ABasePlayer::ABasePlayer()
{
	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	SpringArm->SetRelativeLocation(FVector(0.0f, 80.f, 90.f));
	SpringArm->SetupAttachment(GetRootComponent());
	SpringArm->bUsePawnControlRotation = true;
	SpringArm->TargetArmLength = 300.0f;

	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(SpringArm);

	ChildActor = CreateDefaultSubobject<UChildActorComponent>("ChildActor");
	ChildActor->SetChildActorClass(WeaponClass);
	ChildActor->SetupAttachment(GetMesh(), "HandGrip_R");
}

void ABasePlayer::BeginPlay()
{
	Super::BeginPlay();

	PlayerController = Cast<APlayerController>(GetController());
	if (!PlayerController)
	{
		Destroy();
		return;
	}

	if (PlayerController->PlayerCameraManager)
	{
		PlayerController->PlayerCameraManager->ViewPitchMin = CameraPitchMin;
		PlayerController->PlayerCameraManager->ViewPitchMax = CameraPitchMax;
	}

	CharacterMovement = GetCharacterMovement();
	if (!CharacterMovement)
	{
		Destroy();
		return;
	}

	// Let the camera rotate independently of the character.
	bUseControllerRotationYaw = false;
	bUseControllerRotationPitch = false;
	bUseControllerRotationRoll = false;

	// Enable camera-facing character rotation only during movement input.
	CharacterMovement->bOrientRotationToMovement = false;
	CharacterMovement->bUseControllerDesiredRotation = false;
	CharacterMovement->RotationRate = FRotator(0.0f, 540.0f, 0.0f);

	OnCharacterMovementUpdated.AddUniqueDynamic(this, &ABasePlayer::HandleCharacterMovementUpdated);

	PlayerAnimInstance = Cast<UPlayerAnimInstance>(GetMesh()->GetAnimInstance());
	if(!PlayerAnimInstance)
	{
		Destroy();
		return;
	}

	UUserWidget* HUD = CreateWidget(PlayerController, PlayerHUDClass, "PlayerHUD");
	PlayerHUD = Cast<UPlayerHUD>(HUD);
	if (!PlayerHUD) {
		Destroy();
		return;
	}

	PlayerHUD->AddToViewport();

	Weapon = Cast<ABaseWeapon>(ChildActor->GetChildActor());
	if (Weapon)
	{
		Weapon->SetPlayerHUD(PlayerHUD);
		PlayerAnimInstance->OnActionEnded.AddDynamic(Weapon, &ABaseWeapon::StopAction);
		Weapon->OnPrimaryFire.AddDynamic(PlayerAnimInstance, &UPlayerAnimInstance::FirePrimaryAnimation);
		Weapon->OnSecondaryFire.AddDynamic(PlayerAnimInstance, &UPlayerAnimInstance::FireSecondaryAnimation);
	}

	// Add the Input Mapping Context to the Local Player Subsystem
	if (PlayerController)
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
		{
			if (InputMappingContext)
			{
				// Priority 0 means this context takes precedence over lower-priority contexts
				FModifyContextOptions Options;
				Options.bNotifyUserSettings = true;
				Subsystem->AddMappingContext(InputMappingContext, 0, Options);
			}
		}

		if (UInputDeviceSubsystem* InputDeviceSubsystem = UInputDeviceSubsystem::Get())
		{
			InputDeviceSubsystem->OnInputHardwareDeviceChanged.AddDynamic(this, &ABasePlayer::HandleInputDeviceChanged);
		}
	}

	PlayerController->SetInputMode(FInputModeGameOnly());
	PlayerController->SetShowMouseCursor(false);

	ReplinishAllResources();

	PlayerHUD->SetAirChargeCount(AirBurstChargesCurrent);
	PlayerHUD->SetFuelBarPercent(0.0f);

	MyGameInstance = Cast<UBaseGameInstance>(GetGameInstance());
	if (!MyGameInstance)
	{
		Destroy();
		return;
	}

	MyGameInstance->OnCollectPart.AddDynamic(PlayerHUD, &UPlayerHUD::SetPartsCurrent);
	MyGameInstance->OnUpdateParts.AddDynamic(PlayerHUD, &UPlayerHUD::SetPartsOverworld);

	FVector NextLevelSpawnLocation;
	FRotator NextLevelSpawnRotation;

	bool bHasNextLevelSpawn = MyGameInstance->GetNextLevelSpawn(NextLevelSpawnLocation, NextLevelSpawnRotation);
	if (bHasNextLevelSpawn)
	{
		SetActorLocationAndRotation(NextLevelSpawnLocation, NextLevelSpawnRotation, false, nullptr, ETeleportType::TeleportPhysics);
	}

	// Get current local system time
	FDateTime CurrentLocalTime = FDateTime::Now();
	MyGameInstance->StartLevel(GetWorld()->GetFName(), CurrentLocalTime);
	CurrentLevelName = GetWorld()->GetFName();

	bool bIsOverworld = CurrentLevelName == "LobbyTown";
	int32 PartsMinor = bIsOverworld ? MyGameInstance->GetSpareParts() : 0;
	int32 PartsMajor = bIsOverworld ? MyGameInstance->GetGoldParts() : MyGameInstance->GetLevelBestParts();

	PlayerHUD->SetLevelMode(bIsOverworld, PartsMinor, PartsMajor);

	FPlatformUserId UserId = PlayerController->GetLocalPlayer()->GetPlatformUserId();
	FInputDeviceId DeviceId = UInputDeviceSubsystem::Get()->GetMostRecentlyUsedInputDeviceId(UserId);
	HandleInputDeviceChanged(UserId, DeviceId);

	RemoveAllStatusEffect();
}

void ABasePlayer::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		if (ActionGunPrimary)
		{
			EnhancedInputComponent->BindAction(ActionGunPrimary, ETriggerEvent::Triggered, this, &ABasePlayer::HandleActionGunPrimary);
			//EnhancedInputComponent->BindAction(ActionGunPrimary, ETriggerEvent::Completed, this, &ABasePlayer::HandleActionGunPrimary);
		}

		if(ActionGunSecondary)
		{
			EnhancedInputComponent->BindAction(ActionGunSecondary, ETriggerEvent::Triggered, this, &ABasePlayer::HandleActionGunSecondary);
			//EnhancedInputComponent->BindAction(ActionGunSecondary, ETriggerEvent::Completed, this, &ABasePlayer::HandleActionGunSecondary);
		}

		if(ActionMove)
		{
			EnhancedInputComponent->BindAction(ActionMove, ETriggerEvent::Triggered, this, &ABasePlayer::HandleActionMove);
			EnhancedInputComponent->BindAction(ActionMove, ETriggerEvent::Completed, this, &ABasePlayer::HandleActionMove);
			EnhancedInputComponent->BindAction(ActionMove, ETriggerEvent::Canceled, this, &ABasePlayer::HandleActionMove);
		}

		if(ActionLook)
		{
			EnhancedInputComponent->BindAction(ActionLook, ETriggerEvent::Triggered, this, &ABasePlayer::HandleActionLook);
		}

		if (ActionLookController)
		{
			EnhancedInputComponent->BindAction(ActionLookController, ETriggerEvent::Triggered, this, &ABasePlayer::HandleActionLookController);
		}

		if(ActionInteract)
		{
			EnhancedInputComponent->BindAction(ActionInteract, ETriggerEvent::Triggered, this, &ABasePlayer::HandleActionInteract);
		}

		if(ActionJetPack)
		{
			EnhancedInputComponent->BindAction(ActionJetPack, ETriggerEvent::Triggered, this, &ABasePlayer::HandleActionJetPack);
			EnhancedInputComponent->BindAction(ActionJetPack, ETriggerEvent::Completed, this, &ABasePlayer::HandleActionJetPack);
			EnhancedInputComponent->BindAction(ActionJetPack, ETriggerEvent::Canceled, this, &ABasePlayer::HandleActionJetPack);
		}

		if(ActionJump)
		{
			EnhancedInputComponent->BindAction(ActionJump, ETriggerEvent::Started, this, &ABasePlayer::HandleActionJump);
			EnhancedInputComponent->BindAction(ActionJump, ETriggerEvent::Completed, this, &ABasePlayer::HandleActionJump);
			EnhancedInputComponent->BindAction(ActionJump, ETriggerEvent::Canceled, this, &ABasePlayer::HandleActionJump);

		}

		if(ActionPauseMenu)
		{
			EnhancedInputComponent->BindAction(ActionPauseMenu, ETriggerEvent::Triggered, this, &ABasePlayer::HandleActionPauseMenu);
		}

		if(ActionSideChat)
		{
			EnhancedInputComponent->BindAction(ActionSideChat, ETriggerEvent::Triggered, this, &ABasePlayer::HandleActionSideChat);
		}

		if(ActionTarget)
		{
			EnhancedInputComponent->BindAction(ActionTarget, ETriggerEvent::Started, this, &ABasePlayer::HandleActionTarget);
		}

		if(ActionTargetClear)
		{
			EnhancedInputComponent->BindAction(ActionTargetClear, ETriggerEvent::Triggered, this, &ABasePlayer::HandleActionTargetClear);
		}
	}
}

void ABasePlayer::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);

	ChildActor->SetChildActorClass(WeaponClass);
	ChildActor->SetupAttachment(GetMesh(), "HandGrip_R");
}

//--------------------------------------------------------------//
// Public Access Functions
//--------------------------------------------------------------//
void ABasePlayer::ReplinishJetPackFuel(float amount)
{
	ModifyJetPackFuel(amount);
}

void ABasePlayer::ReplinishAirBlastCharge(float amount, bool overflow)
{
	ModifyAirBlastCharge(amount, overflow);
}

void ABasePlayer::ReplinishAllAirBlastCharge()
{
	AirBurstChargesCurrent = AirBurstChargesMax;
}

void ABasePlayer::ReplinishHealth(int32 Amount)
{
	HealthComponent->Heal(Amount);
	PlayerHUD->SetHealthBar(FMath::CeilToInt(HealthComponent->GetCurrentHealth()));
}

void ABasePlayer::ReplinishAllResources(bool AndHealth)
{
	ReplinishJetPackFuel(1.0f);
	ReplinishAllAirBlastCharge();

	if(AndHealth)
	{
		HealthComponent->ResetHealth();
		PlayerHUD->SetHealthBar(FMath::CeilToInt(HealthComponent->GetCurrentHealth()));
	}
}

void ABasePlayer::DoLevelComplete()
{
	MyGameInstance->SubmitLevel(GetWorld()->GetFName(), FDateTime::Now());

	// Display Victory UI
}

void ABasePlayer::SetInteractObject(TScriptInterface<IInteractInterface> InteractableActor, const FText InteractText)
{
	TArray<FKey> Keys;
	Keys = GetKeysForInputAction(ActionInteract);

	if (!Keys.IsEmpty())
	{
		int index = CurrentInputDeviceType == EHardwareDevicePrimaryType::Gamepad;
		FKey Key = Keys[index];

		FText FormattedText = FText::FromString(" - " + InteractText.ToString());
		PlayerHUD->SetInteractText(FormattedText, Key);
		SelectedInteractable = InteractableActor;
	}
}

void ABasePlayer::ResetInteractObject()
{
	PlayerHUD->SetInteractText(FText::GetEmpty(), FKey());
	SelectedInteractable = nullptr;
}

void ABasePlayer::ChangeLevel(FName LevelName, FVector SpawnLocation, FRotator SpawnRotation, bool bShowLevelStats)
{
	MyGameInstance->SubmitLevel(GetWorld()->GetFName(), FDateTime::Now());

	if (bShowLevelStats)
	{
		//UI Stuff
		PlayerHUD->ShowStatsFrame();
		PlayerController->SetInputMode(FInputModeUIOnly());
		PlayerController->SetShowMouseCursor(true);

		MyGameInstance->ChangeLevelPrep(LevelName, SpawnLocation, SpawnRotation);
	}
	else 
	{
		MyGameInstance->ChangeLevelPrep(LevelName, SpawnLocation, SpawnRotation);
		MyGameInstance->ChangeLevel();
	}
}

void ABasePlayer::SetCheckpoint(FVector Location)
{
	CheckpointLocation = Location;
}

//--------------------------------------------------------------//
// InputAction Functions
//--------------------------------------------------------------//
void ABasePlayer::HandleActionLook(const FInputActionValue& Value)
{
	const UCameraUserSettings* Settings = UCameraUserSettings::Get();
	const float Sensitivity = FMath::Clamp(Settings->CameraSensitivity, 0.1f, 3.0f);
	const float PitchDirection = Settings->bInvertCameraY ? 1.0f : -1.0f;
	const FVector2D LookInput = Value.Get<FVector2D>();

	const float YawInput = LookInput.X * Sensitivity;
	const float PitchInput = LookInput.Y * Sensitivity * PitchDirection;

	if (SelectedTarget.IsValid())
	{
		UpdateTargetCamera(YawInput, PitchInput);
	}
	else
	{
		AddControllerYawInput(YawInput);
		AddControllerPitchInput(PitchInput);
	}
}

void ABasePlayer::HandleActionLookController(const FInputActionValue& Value)
{
	const UCameraUserSettings* Settings = UCameraUserSettings::Get();
	const float Sensitivity = FMath::Clamp(Settings->CameraSensitivity, 0.1f, 3.0f);
	const float PitchDirection = Settings->bInvertCameraY ? -1.0f : 1.0f;
	const FVector2D LookInput = Value.Get<FVector2D>();

	const float YawInput = LookInput.X * Sensitivity;
	const float PitchInput = LookInput.Y * Sensitivity * PitchDirection;

	if (SelectedTarget.IsValid())
	{
		UpdateTargetCamera(YawInput, PitchInput);
	}
	else
	{
		AddControllerYawInput(YawInput * 0.5f);
		AddControllerPitchInput(PitchInput * 0.5f);
	}
}

void ABasePlayer::HandleActionMove(const FInputActionValue& Value)
{
	const FVector2D MovementVector = Value.Get<FVector2D>();
	if (Controller != nullptr)
	{
		// find out which way is forward
		const FRotator Rotation = Controller->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);

		// get forward vector
		const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
		AddMovementInput(ForwardDirection, MovementVector.Y);

		// get right vector 
		const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);
		AddMovementInput(RightDirection, MovementVector.X);
	}

	UpdateTargetCamera();
}

void ABasePlayer::HandleCharacterMovementUpdated(float DeltaSeconds, FVector OldLocation, FVector OldVelocity)
{
	if (CharacterMovement)
	{
		const float RotationSpeedThreshold = 1.0f;
		CharacterMovement->bUseControllerDesiredRotation =
			GetVelocity().SizeSquared() > FMath::Square(RotationSpeedThreshold);
	}
}

void ABasePlayer::HandleActionGunPrimary(const FInputActionValue& Value)
{
	if (Weapon)
	{
		Weapon->PrimaryFire();
	}
}

void ABasePlayer::HandleActionGunSecondary(const FInputActionValue& Value)
{
	if (Weapon)
	{
		Weapon->SecondaryFire();
	}
}

void ABasePlayer::HandleActionInteract(const FInputActionValue& Value)
{
	if(SelectedInteractable)
	{
		SelectedInteractable->DoInteract(this);
	}
}

void ABasePlayer::HandleActionJetPack(const FInputActionValue& Value)
{
	//If in Air start JetPack logic
	if (!CharacterMovement) return;

	if(Value.Get<bool>())
	{
		if(HasJetPackFuel() && CurrentLevelName != "LobbyTown")
		{
			// Triggered fires repeatedly; only initialize thrust once.
			if (!GetWorld()->GetTimerManager().IsTimerActive(JetPackConsumeTimerHandle))
			{
				bool bIsJetPackWarmingUp = GetWorld()->GetTimerManager().IsTimerActive(JetPackReplinishStartTimerHandle);
				JetPackFuelReplinishStop();

				// If the JetPack is activated while the player is falling, we want to prevent further downward velocity. 
				// However we don't want the player to tap jetpack to keep InAir velocity maxed.
				if (!bIsJetPackWarmingUp)
				{
					CharacterMovement->Velocity.Z = FMath::Max(CharacterMovement->Velocity.Z, 0.0f);
					//UE_LOG(LogTemp, Display, TEXT("JetPack activated while falling, preventing further downward velocity."));
				}

				float TickRate = 1.0f / JetPackConsumeTickRate;
				GetWorld()->GetTimerManager().SetTimer(JetPackConsumeTimerHandle, this, &ABasePlayer::JetPackFuelConsumeTick, TickRate, true);

				// Apply thrust immediately instead of waiting for the first timer tick.
				JetPackFuelConsumeTick();
			}
		}
		else
		{
			JetPackFuelConsumeStop(); //Stop JetPack Fuel Consumption and start Replinish if we are not using JetPack
		}
	}
	else
	{
		JetPackFuelConsumeStop(); //Stop JetPack Fuel Consumption and start Replinish if we are not using JetPack
	}
}

void ABasePlayer::HandleActionJump(const FInputActionValue& Value)
{
	if(!CharacterMovement) return;

	if (Value.Get<bool>())
	{
		if (CharacterMovement->IsMovingOnGround())
		{
			Jump();
		}
		else
		{
			if (FMath::IsNearlyEqual(AirBurstChargesCurrent, 1.0f) || AirBurstChargesCurrent > 1.0f)
			{
				//Consume AirBurst Charge
				ModifyAirBlastCharge(-1.0f);

				// Give the air jump its full upward speed regardless of falling speed.
				// Preserve horizontal velocity and any faster existing ascent.
				LaunchCharacter(FVector(0.0f, 0.0f, AirBurstVerticalSpeed), false, true);
			}
		}
	}
	else
	{
		StopJumping();
	}
}

void ABasePlayer::HandleActionPauseMenu(const FInputActionValue& Value)
{
	MyGameInstance->QuitToMenu();
}

void ABasePlayer::HandleActionSideChat(const FInputActionValue& Value)
{
}

void ABasePlayer::HandleActionTarget(const FInputActionValue& Value)
{
	AActor* NewSelectedTarget = GetBestZTarget(ECC_Pawn);
	if (!IsValid(NewSelectedTarget) || SelectedTarget == NewSelectedTarget)
	{
		ClearTarget();
	}
	else
	{
		SetTarget(NewSelectedTarget);
	}
}

void ABasePlayer::HandleActionTargetClear(const FInputActionValue& Value)
{
	ClearTarget();
}

void ABasePlayer::HandleInputDeviceChanged(const FPlatformUserId UserId, const FInputDeviceId DeviceId)
{
	// Ensure the input change belongs to this local player (important for local multiplayer)
	if (UserId != GetPlatformUserId())
	{
		return;
	}

	if (UInputDeviceSubsystem* InputDeviceSubsystem = UInputDeviceSubsystem::Get())
	{
		const FHardwareDeviceIdentifier HardwareDevice = InputDeviceSubsystem->GetInputDeviceHardwareIdentifier(DeviceId);

		if (HardwareDevice.PrimaryDeviceType == EHardwareDevicePrimaryType::Gamepad)
		{
			CurrentInputDeviceType = EHardwareDevicePrimaryType::Gamepad;
			PlayerController->SetShowMouseCursor(false); // Hide the mouse cursor when using a gamepad.
		}
		else if (HardwareDevice.PrimaryDeviceType == EHardwareDevicePrimaryType::KeyboardAndMouse)
		{
			CurrentInputDeviceType = EHardwareDevicePrimaryType::KeyboardAndMouse;

			UGameViewportClient* ViewportClient = GetWorld()->GetGameViewport();
			if (ViewportClient)
			{
				bool bIgnoreInput = ViewportClient->IgnoreInput();
				PlayerController->SetShowMouseCursor(bIgnoreInput); // Show the mouse cursor if input is ignored (e.g., when a UI menu is open), otherwise hide it.
			}
		}
	}
}

void ABasePlayer::FellOutOfWorld(const UDamageType& dmgType)
{
	if (CheckpointLocation != FVector::ZeroVector)
	{
		SetActorLocation(CheckpointLocation, false, nullptr, ETeleportType::TeleportPhysics);
		ReplinishAllResources(true);
	}
	else
	{
		// If no checkpoint is set, respawn at the default spawn location.
		FVector DefaultSpawnLocation = PlayerController->GetSpawnLocation();
		SetActorLocation(DefaultSpawnLocation, false, nullptr, ETeleportType::TeleportPhysics);
		ReplinishAllResources(true);
	}
}

void ABasePlayer::HandleHit(float HealthPercent, const UDamageType* DamageType)
{
	Super::HandleHit(HealthPercent, DamageType);

	PlayerHUD->SetHealthBar(FMath::CeilToInt(HealthPercent)); //Change to int32
}

void ABasePlayer::HandleDeath(float HealthPercent)
{
	RemoveAllStatusEffect();

	if(CheckpointLocation != FVector::ZeroVector)
	{
		SetActorLocation(CheckpointLocation, false, nullptr, ETeleportType::TeleportPhysics);
		ReplinishAllResources(true);
	}
	else
	{
		// If no checkpoint is set, respawn at the default spawn location.
		FVector DefaultSpawnLocation = PlayerController->GetSpawnLocation();
		SetActorLocation(DefaultSpawnLocation, false, nullptr, ETeleportType::TeleportPhysics);
		ReplinishAllResources(true);
	}
}

void ABasePlayer::ApplyStun()
{
	Super::ApplyStun();
	DisableInput(Cast<APlayerController>(GetController()));
}

void ABasePlayer::RemoveStun()
{
	Super::RemoveStun();
	EnableInput(Cast<APlayerController>(GetController()));
}

//--------------------------------------------------------------//
// Utility Functions
//--------------------------------------------------------------//
TArray<FKey> ABasePlayer::GetKeysForInputAction(const UInputAction* InputAction) const
{
	if (!PlayerController || !InputAction)
	{
		return {};
	}

	if (ULocalPlayer* LocalPlayer = PlayerController->GetLocalPlayer())
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
		{
			// Returns all keys mapped to this action in currently active Input Mapping Contexts
			return Subsystem->QueryKeysMappedToAction(InputAction);
		}
	}

	return {};
}

bool ABasePlayer::IsUsingGamepad() const
{
	if (UInputDeviceSubsystem* InputDeviceSubsystem = UInputDeviceSubsystem::Get())
	{
		// Get the PlatformUserId for this specific PlayerController
		const FPlatformUserId UserId = GetPlatformUserId();

		// Query the most recently used hardware device
		const FHardwareDeviceIdentifier DeviceId = InputDeviceSubsystem->GetMostRecentlyUsedHardwareDevice(UserId);

		// Check PrimaryDeviceType (Gamepad, KeyboardAndMouse, Touch, etc.)
		return DeviceId.PrimaryDeviceType == EHardwareDevicePrimaryType::Gamepad;
	}

	return false;
}

//--------------------------------------------------------------//
// JetPack Functions
//--------------------------------------------------------------//
void ABasePlayer::ModifyJetPackFuel(float Amount)
{
	JetPackFuelCurrent = FMath::Clamp(JetPackFuelCurrent + Amount, 0.0f, 1.0f);

	PlayerHUD->SetFuelBarPercent(1.0f - JetPackFuelCurrent);
}

void ABasePlayer::ModifyAirBlastCharge(float Amount, bool Overflow)
{
	if (Overflow)
	{
		//Allow for overflow of charge amount, so we can have a partial charge that will be added to the next full charge
		AirBurstChargesCurrent = FMath::Clamp(AirBurstChargesCurrent + Amount, 0.0f, AirBurstChargesMax);
	}
	else
	{
		//Clamp to nearest whole number, so we don't start partially charging a new charge when we don't want to overflow to next charge
		AirBurstChargesCurrent = FMath::Clamp(AirBurstChargesCurrent + Amount, 0.0f, FMath::CeilToFloat(AirBurstChargesCurrent));
		AirBurstChargesCurrent = FMath::Clamp(AirBurstChargesCurrent, 0.0f, AirBurstChargesMax); // Clamp to max charges
	}

	if(AirBurstChargesCurrent < AirBurstChargesMax)
	{
		if(!GetWorld()->GetTimerManager().IsTimerActive(AirBurstTimerHandle))
		{
			GetWorld()->GetTimerManager().SetTimer(AirBurstTimerHandle, this, &ABasePlayer::AirBlastReplinishTick, 1.0f, true);
		}
	}

	PlayerHUD->SetAirChargeCount(AirBurstChargesCurrent);
}

void ABasePlayer::JetPackFuelConsumeTick()
{
	ModifyJetPackFuel(-JetPackConsumePerTick);

	FVector Velocity = CharacterMovement->Velocity;
	if (Velocity.Z < JetPackMaxVerticalSpeed)
	{ 
		CharacterMovement->AddImpulse(FVector(0.0f, 0.0f, JetPackImpulsePerTick), true);
	}

	if (!HasJetPackFuel())
	{
		JetPackFuelConsumeStop();
	}
}

void ABasePlayer::JetPackFuelConsumeStop()
{
	GetWorld()->GetTimerManager().ClearTimer(JetPackConsumeTimerHandle);

	// Start Replinish Timer if not already started
	if (!GetWorld()->GetTimerManager().IsTimerActive(JetPackReplinishStartTimerHandle))
	{
		GetWorld()->GetTimerManager().SetTimer(JetPackReplinishStartTimerHandle, this, &ABasePlayer::JetPackFuelReplinishStart, JetPackReplinishTimer, false);
	}
}

void ABasePlayer::JetPackFuelReplinishStart()
{
	float TickRate = 1.0f / JetPackRefuelTickRate;
	GetWorld()->GetTimerManager().SetTimer(JetPackReplinishTimerHandle, this, &ABasePlayer::JetPackFuelReplinishTick, TickRate, true);
}

void ABasePlayer::JetPackFuelReplinishTick()
{
	if(CharacterMovement->IsMovingOnGround())
	{
		ModifyJetPackFuel(JetPackRefuelPerTick * JetPackRefuelGroundMultiplier);
	}
	else
	{
		ModifyJetPackFuel(JetPackRefuelPerTick);
	}

	if(FMath::IsNearlyEqual(JetPackFuelCurrent, 1.0f))
	{
		JetPackFuelReplinishStop();
	}
}

void ABasePlayer::JetPackFuelReplinishStop()
{
	GetWorld()->GetTimerManager().ClearTimer(JetPackReplinishTimerHandle);
	GetWorld()->GetTimerManager().ClearTimer(JetPackReplinishStartTimerHandle);
}

void ABasePlayer::AirBlastReplinishTick()
{
	if(CharacterMovement->IsFalling() || CharacterMovement->IsFlying())
	{
		ModifyAirBlastCharge(AirBurstReplinishPerTick * AirBurstReplinishFlightMultiplier, true);
	}
	else
	{
		ModifyAirBlastCharge(AirBurstReplinishPerTick, true);
	}

	if(FMath::IsNearlyEqual(AirBurstChargesCurrent, AirBurstChargesMax))
	{
		GetWorld()->GetTimerManager().ClearTimer(AirBurstTimerHandle);
	}
}

//--------------------------------------------------------------//
// Targeting Functions
//--------------------------------------------------------------//
AActor* ABasePlayer::GetBestZTarget(ECollisionChannel TraceChannel)
{
	UWorld* World = GetWorld();
	if (!World || !PlayerController || !PlayerController->PlayerCameraManager) return nullptr;

	// Use Camera origin and forward vector instead of character mesh alignment
	FVector ConeOrigin = PlayerController->PlayerCameraManager->GetCameraLocation();
	FVector ConeForward = PlayerController->PlayerCameraManager->GetCameraRotation().Vector();

	TArray<FOverlapResult> OverlapResults;
	FCollisionShape SphereShape = FCollisionShape::MakeSphere(TargetAcquireDistance);
	FCollisionQueryParams OverlapParams(SCENE_QUERY_STAT(ZTargetOverlap), false, this);

	bool bHasOverlap = World->OverlapMultiByChannel(
		OverlapResults,
		ConeOrigin,
		FQuat::Identity,
		TraceChannel,
		SphereShape,
		OverlapParams
	);

	if(!bHasOverlap || OverlapResults.Num() == 0) return nullptr;

	float HalfAngleRadians = FMath::DegreesToRadians(TargetConeAngleDegrees * 0.5f);
	float CosThreshold = FMath::Cos(HalfAngleRadians);

	AActor* BestTarget = nullptr;
	float BestScore = -1.0f; // Dot product ranges from CosThreshold to 1.0 (perfect alignment)

	for (const FOverlapResult& Result : OverlapResults)
	{
		AActor* TargetActor = Result.GetActor();
		if (!TargetActor || TargetActor == this) continue;

		// Skip the currently selected target if there are other potential targets available, to allow for target switching
		if(SelectedTarget.IsValid() && TargetActor == SelectedTarget.Get() && OverlapResults.Num() > 1)
		{
			continue; 
		}

		// Skip actors that aren't targetable (e.g., check via Gameplay Tags or an Interface)
		ITargetInterface* TargetInterface = Cast<ITargetInterface>(TargetActor);
		if (!TargetInterface || !TargetInterface->IsTargetable()) continue;

		FVector TargetLocation = TargetActor->GetActorLocation();
		FVector DirToTarget = TargetLocation - ConeOrigin;
		float DistanceSqr = DirToTarget.SizeSquared();

		if (DistanceSqr < KINDA_SMALL_NUMBER) continue;

		DirToTarget.Normalize();

		// Check if actor is within the camera's vision cone
		float DotToTarget = FVector::DotProduct(ConeForward, DirToTarget);
		if (DotToTarget >= CosThreshold)
		{
			FHitResult HitResult;
			FCollisionQueryParams TraceParams(SCENE_QUERY_STAT(ZTargetVisibility), true, this);

			bool bHitObstacle = World->LineTraceSingleByChannel(
				HitResult,
				ConeOrigin,
				TargetLocation,
				TraceChannel,
				TraceParams
			);

			// If path is unoccluded, evaluate its alignment score
			if (!bHitObstacle || HitResult.GetActor() == TargetActor)
			{
				// Score based on screen-center alignment (DotToTarget closer to 1.0 is better)
				// Optional: You can combine this with distance if you prefer proximity over screen-centering
				if (DotToTarget > BestScore)
				{
					BestScore = DotToTarget;
					BestTarget = TargetActor;
				}
			}
		}
	}

	return BestTarget;
}

void ABasePlayer::UpdateTargetCamera(float Yaw, float Pitch)
{
	if (SelectedTarget.IsValid())
	{
		FVector TargetLocation = SelectedTarget->GetActorLocation();
		FVector CameraLocation = Camera->GetComponentLocation();
		FVector DirectionToTarget = (TargetLocation - CameraLocation).GetSafeNormal();
		FRotator TargetFacingRotation = DirectionToTarget.Rotation();

		FRotator CurrentRotation = PlayerController->GetControlRotation();
		FRotator DesiredRotation = FMath::RInterpTo(CurrentRotation, TargetFacingRotation, GetWorld()->GetDeltaSeconds(), TargetSnapInterpSpeed);

		DesiredRotation.Yaw += Yaw * TargetedLookSensitivity;
		DesiredRotation.Pitch = FMath::Clamp(
			FRotator::NormalizeAxis(DesiredRotation.Pitch),
			CameraPitchMin,
			CameraPitchMax
		);

		PlayerController->SetControlRotation(DesiredRotation);
	}
}

void ABasePlayer::TrackAcquiredTarget()
{
	if (!PlayerController || !PlayerController->PlayerCameraManager || !SelectedTarget.IsValid())
	{
		ClearTarget();
		return;
	}

	FVector ConeOrigin = PlayerController->PlayerCameraManager->GetCameraLocation();
	FVector ConeForward = PlayerController->PlayerCameraManager->GetCameraRotation().Vector();

	FVector TargetLocation = SelectedTarget->GetActorLocation() - ConeOrigin;
	float DistanceSqr = TargetLocation.SizeSquared();

	float MaxDistanceSqr = TargetAcquireDistance * TargetAcquireDistance;
	if(DistanceSqr > MaxDistanceSqr || DistanceSqr < KINDA_SMALL_NUMBER)
	{
		ClearTarget();
		return;
	}

	TargetLocation.Normalize();

	float CurrentDot = FVector::DotProduct(ConeForward, TargetLocation);

	float HalfAngleRadians = FMath::DegreesToRadians(TargetBreakDelta);
	float CosBreakThreshold = FMath::Cos(HalfAngleRadians);

	if(CurrentDot < CosBreakThreshold)
	{
		ClearTarget();	
	}
}

void ABasePlayer::SetTarget(AActor* NewTarget)
{
	if (!IsValid(NewTarget))
	{
		ClearTarget();
		return;
	}

	SelectedTarget = NewTarget;
	TargetGraceTimeValue = 0.0f;

	if (PlayerHUD)
	{
		PlayerHUD->SetTargetActor(NewTarget);
	}

	GetWorld()->GetTimerManager().SetTimer(
		TargetTrackTimerHandle,
		this,
		&ABasePlayer::TrackAcquiredTarget,
		TargetTrackingUpdateInterval,
		true
	);
}

void ABasePlayer::ClearTarget()
{
	SelectedTarget = nullptr;

	if (PlayerHUD)
	{
		PlayerHUD->SetTargetActor(nullptr);
	}

	TargetGraceTimeValue = 0.0f;

	GetWorld()->GetTimerManager().ClearTimer(TargetTrackTimerHandle);
}