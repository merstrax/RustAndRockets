#include "Actors/Enemies/EnemyThwacker.h"
#include "Actors/BasePlayer.h"
#include "Actors/BaseProjectile.h"

#include "Engine/World.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Navigation/PathFollowingComponent.h"
#include "AIController.h"
#include "TimerManager.h"

AEnemyThwacker::AEnemyThwacker()
{
    LobProjectileClass = ABaseProjectile::StaticClass();
}

bool AEnemyThwacker::InMeleeRange() const
{
    const FVector Offset = TargetPlayer->GetActorLocation() - GetActorLocation();
    return Offset.Size2D() <= MeleeRange && FMath::Abs(Offset.Z) <= MeleeHeightTolerance;
}

bool AEnemyThwacker::ChaseTarget()
{
    AAIController* AI = Cast<AAIController>(GetController());
    if (!AI || !IsValid(TargetPlayer) || AttackState != EThwackerState::Chase) return false;

    GetCharacterMovement()->MaxWalkSpeed = ChaseSpeed;

    if (AI->GetMoveStatus() == EPathFollowingStatus::Idle)
    {
        return AI->MoveToActor(TargetPlayer, MeleeRange * 0.5f, false) != EPathFollowingRequestResult::Failed;
    }

    return true;
}

bool AEnemyThwacker::TryAttack(EThwackerState Action)
{
    if (!IsValid(TargetPlayer)) return false;
    if (AttackState != EThwackerState::Chase) return AttackState == Action;

    if (Action == EThwackerState::Lob)
    {
        const float Height = TargetPlayer->GetActorLocation().Z - GetActorLocation().Z;
        if (!LobProjectileClass || Height < LobHeightThreshold 
            || TargetPlayer->GetCharacterMovement()->IsMovingOnGround()) return false;
    }
    else if (Action != EThwackerState::Melee || !InMeleeRange())
    {
        return false;
    }

    AttackState = Action;
    StopMovement();
    FaceTarget();

	//TODO: Bind to animation notify instead of using timers.
    GetWorldTimerManager().SetTimer(AttackTimer, this, &AEnemyThwacker::ResolveAttack, AttackWindup, false);

    OnAttackStarted(AttackState);
    return true;
}

void AEnemyThwacker::ResolveAttack()
{
    if (AttackState != EThwackerState::Melee && AttackState != EThwackerState::Lob) return;

    const bool bLob = AttackState == EThwackerState::Lob;
    AttackState = EThwackerState::Recovery;

    //TODO: Bind to animation notify instead of using timers.
    GetWorldTimerManager().SetTimer(AttackTimer, this, &AEnemyThwacker::FinishRecovery, bLob ? LobRecoveryTime : MeleeRecoveryTime, false);

    if (bLob)
    {
        LobProjectile();
    }
    else if(InMeleeRange()) 
    {
        DamagePlayer();
    }
}

void AEnemyThwacker::LobProjectile()
{
    FActorSpawnParameters Params;
    Params.Owner = this;
    Params.Instigator = this;
    Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

    const FVector Start = GetPawnViewLocation();
	const FVector Destination = TargetPlayer->GetActorLocation() + FVector::UpVector * 50.f;

    ABaseProjectile* Projectile = GetWorld()->SpawnActor<ABaseProjectile>(LobProjectileClass, Start, GetActorRotation(), Params);
    if (!IsValid(Projectile)) return;

    UProjectileMovementComponent* Motion = Projectile->FindComponentByClass<UProjectileMovementComponent>();
    if (!Motion)
    {
        Projectile->Destroy();
        return;
    }

    // Use the actual spawn position in case collision handling adjusted it.
    const FVector Offset = Destination - Projectile->GetActorLocation();

    const float HorizontalSpeed = 950.f;
    const float FlightTime = FMath::Max(Offset.Size2D() / HorizontalSpeed, 0.1f);

    const float GravityZ = Motion->GetGravityZ();
    FVector LaunchVelocity = Offset / FlightTime;
    LaunchVelocity.Z -= 0.5f * GravityZ * FlightTime;

    Motion->MaxSpeed = 0.f;
    Motion->Velocity = LaunchVelocity;
    Motion->UpdateComponentVelocity();

    if (Motion->bRotationFollowsVelocity)
    {
        Projectile->SetActorRotation(LaunchVelocity.Rotation());
    }

    // Keep the projectile alive long enough to reach the destination.
    if (Projectile->GetLifeSpan() > 0.f && Projectile->GetLifeSpan() < FlightTime + 0.5f)
    {
        Projectile->SetLifeSpan(FlightTime + 0.5f);
    }
}

void AEnemyThwacker::FinishRecovery()
{
    AttackState = EThwackerState::Chase;
}

void AEnemyThwacker::ExitCombat()
{
    GetWorldTimerManager().ClearTimer(AttackTimer);
    AttackState = EThwackerState::Chase;
}
