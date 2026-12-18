#pragma once

#include "CoreMinimal.h"
#include "Actors/BaseEnemy.h"
#include "EnemyCharger.generated.h"

UENUM(BlueprintType)
enum class EChargerState : uint8 { Ready, ChargeUp, Charging, Recoil };

UCLASS()
class RUSTANDROCKETS_API AEnemyCharger : public ABaseEnemy
{
    GENERATED_BODY()

public:
    virtual void Tick(float DeltaTime) override;
    void BeginChargeUp();

protected:
    UPROPERTY(BlueprintReadOnly, Category = "Charger")
    EChargerState ChargeState = EChargerState::Ready;

    UPROPERTY(EditDefaultsOnly, Category = "Charger", meta = (ClampMin = "0.01"))
    float ChargeUpDuration = 1.5f;

    UPROPERTY(EditDefaultsOnly, Category = "Charger", meta = (ClampMin = "1"))
    float ChargeSpeed = 1200.f;

    UPROPERTY(EditDefaultsOnly, Category = "Charger", meta = (ClampMin = "1"))
    float MaxChargeDistance = 2000.f;

    UPROPERTY(EditDefaultsOnly, Category = "Charger", meta = (ClampMin = "0.01"))
    float RecoilDuration = 2.f;

protected:
    virtual void BeginPlay() override;
    virtual void ExitCombat() override;
    virtual bool IsCommitted() const override;

    UFUNCTION(BlueprintImplementableEvent, Category = "Charger")
    void OnChargeStateChanged(EChargerState NewState);

private:
    FTimerHandle ChargeTimer;
    FVector ChargeDirection;
    FVector ChargeOrigin;

private:
    UFUNCTION()
    void HandleChargeHit(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit);

    void StartCharge();
    void StartRecoil();
    void FinishRecoil();
};
