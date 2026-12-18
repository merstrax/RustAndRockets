#pragma once

#include "CoreMinimal.h"
#include "Actors/BaseEnemy.h"
#include "EnemyThwacker.generated.h"

class ABaseProjectile;

UENUM(BlueprintType)
enum class EThwackerState : uint8 { Chase, Melee, Lob, Recovery };

UCLASS()
class RUSTANDROCKETS_API AEnemyThwacker : public ABaseEnemy
{
    GENERATED_BODY()

public:
    AEnemyThwacker();
    bool TryAttack(EThwackerState Action);
    bool ChaseTarget();

    UFUNCTION(BlueprintCallable, Category = "Thwacker")
    void ResolveAttack();

protected:
    UPROPERTY(BlueprintReadOnly, Category = "Thwacker")
    EThwackerState AttackState = EThwackerState::Chase;

    UPROPERTY(EditDefaultsOnly, Category = "Thwacker", meta = (ClampMin = "1"))
    float ChaseSpeed = 450.f;

    UPROPERTY(EditDefaultsOnly, Category = "Thwacker", meta = (ClampMin = "1"))
    float MeleeRange = 175.f;

    UPROPERTY(EditDefaultsOnly, Category = "Thwacker", meta = (ClampMin = "0"))
    float MeleeHeightTolerance = 100.f;

    UPROPERTY(EditDefaultsOnly, Category = "Thwacker", meta = (ClampMin = "0"))
    float LobHeightThreshold = 250.f;

    UPROPERTY(EditDefaultsOnly, Category = "Thwacker")
    TSubclassOf<ABaseProjectile> LobProjectileClass;

    UPROPERTY(EditDefaultsOnly, Category = "Thwacker", meta = (ClampMin = "0.1"))
    float LobFlightTime = 1.25f;

    UPROPERTY(EditDefaultsOnly, Category = "Thwacker", meta = (ClampMin = "0.01"))
    float AttackWindup = 0.4f;

    UPROPERTY(EditDefaultsOnly, Category = "Thwacker", meta = (ClampMin = "0.01"))
    float MeleeRecoveryTime = 1.f;

    UPROPERTY(EditDefaultsOnly, Category = "Thwacker", meta = (ClampMin = "0.01"))
    float LobRecoveryTime = 2.f;

protected:
    virtual void ExitCombat() override;

    UFUNCTION(BlueprintImplementableEvent, Category = "Thwacker")
    void OnAttackStarted(EThwackerState Action);

private:
    FTimerHandle AttackTimer;

private:
    bool InMeleeRange() const;
    void LobProjectile();
    void FinishRecovery();
};
