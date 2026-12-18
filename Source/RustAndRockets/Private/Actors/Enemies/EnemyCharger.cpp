#include "Actors/Enemies/EnemyCharger.h"
#include "Actors/BasePlayer.h"
#include "Controller/BaseAIController.h"

#include "GameFramework/CharacterMovementComponent.h"
#include "Components/CapsuleComponent.h"
#include "TimerManager.h"

void AEnemyCharger::BeginPlay()
{
    Super::BeginPlay();

    GetCapsuleComponent()->OnComponentHit.AddDynamic(this, &AEnemyCharger::HandleChargeHit);
}

bool AEnemyCharger::IsCommitted() const
{
    return ChargeState == EChargerState::Charging || ChargeState == EChargerState::Recoil;
}

void AEnemyCharger::BeginChargeUp()
{
    if (ChargeState != EChargerState::Ready || !IsValid(TargetPlayer)) return;

    StopMovement();
    FaceTarget();

    ChargeState = EChargerState::ChargeUp;
    SetActorTickEnabled(true);

    GetWorldTimerManager().SetTimer(ChargeTimer, this, &AEnemyCharger::StartCharge, ChargeUpDuration, false);

    OnChargeStateChanged(ChargeState);
}

void AEnemyCharger::StartCharge()
{
    ABaseAIController* AI = Cast<ABaseAIController>(GetController());
    if (!AI) return;

    AI->RefreshTarget();

    if (ChargeState != EChargerState::ChargeUp || !IsValid(TargetPlayer)) return;

    FaceTarget();

    ChargeOrigin = GetActorLocation();
    ChargeDirection = GetActorForwardVector().GetSafeNormal2D();
    ChargeState = EChargerState::Charging;
    GetCharacterMovement()->MaxWalkSpeed = ChargeSpeed;

    GetWorldTimerManager().SetTimer(ChargeTimer, this, &AEnemyCharger::StartRecoil, MaxChargeDistance / ChargeSpeed, false);

    OnChargeStateChanged(ChargeState);
}

void AEnemyCharger::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    if (ChargeState == EChargerState::ChargeUp && IsValid(TargetPlayer))
    {
        FaceTarget();
    }
    else if (ChargeState == EChargerState::Charging)
    {
        const double Remaining = MaxChargeDistance - FVector::Dist2D(ChargeOrigin, GetActorLocation());
        if (Remaining <= 1.0)
        {
            StartRecoil();
            return;
        }

        UCharacterMovementComponent* Movement = GetCharacterMovement();
        Movement->MaxWalkSpeed = FMath::Min<double>(ChargeSpeed, Remaining / FMath::Max(DeltaTime, SMALL_NUMBER));

        const double VerticalSpeed = Movement->Velocity.Z;
        Movement->Velocity = ChargeDirection * Movement->MaxWalkSpeed;
        Movement->Velocity.Z = VerticalSpeed;

        AddMovementInput(ChargeDirection);
    }
}

void AEnemyCharger::HandleChargeHit(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
    if (ChargeState != EChargerState::Charging || !Hit.bBlockingHit || GetCharacterMovement()->IsWalkable(Hit)) return;

    const bool bHitPlayer = IsValid(TargetPlayer) && OtherActor == TargetPlayer;
    StartRecoil();

    if (bHitPlayer) DamagePlayer();
}

void AEnemyCharger::StartRecoil()
{
    ChargeState = EChargerState::Recoil;

    SetActorTickEnabled(false);
    StopMovement();

    GetWorldTimerManager().SetTimer(ChargeTimer, this, &AEnemyCharger::FinishRecoil, RecoilDuration, false);

    OnChargeStateChanged(ChargeState);
}

void AEnemyCharger::FinishRecoil()
{
    ChargeState = EChargerState::Ready;
}

void AEnemyCharger::ExitCombat()
{
    GetWorldTimerManager().ClearTimer(ChargeTimer);
    SetActorTickEnabled(false);
    ChargeState = EChargerState::Ready;
}
