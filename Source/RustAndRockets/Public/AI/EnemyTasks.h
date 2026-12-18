#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "EnemyTasks.generated.h"

UCLASS()
class RUSTANDROCKETS_API UBTTask_RefreshEnemyTarget : public UBTTaskNode
{
    GENERATED_BODY()

protected:
    virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
};

UENUM()
enum class EEnemyAction : uint8 { Charge, Lob, Melee, Chase, ReturnHome, Patrol, Guard };

UCLASS()
class RUSTANDROCKETS_API UBTTask_EnemyAction : public UBTTaskNode
{
    GENERATED_BODY()

public:
    UPROPERTY(EditAnywhere, Category = "Enemy")
    EEnemyAction Action = EEnemyAction::Guard;

    UPROPERTY(EditDefaultsOnly, Category = "Enemy")
    FName TargetKey = TEXT("TargetPlayer");

    virtual FString GetStaticDescription() const override;

protected:
    virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
};
