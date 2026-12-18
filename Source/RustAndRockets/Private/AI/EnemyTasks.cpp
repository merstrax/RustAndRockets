#include "AI/EnemyTasks.h"
#include "Actors/Enemies/EnemyCharger.h"
#include "Actors/Enemies/EnemyThwacker.h"
#include "Controller/BaseAIController.h"

#include "BehaviorTree/BehaviorTreeComponent.h"
#include "BehaviorTree/BlackboardComponent.h"

EBTNodeResult::Type UBTTask_RefreshEnemyTarget::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
    ABaseAIController* AI = Cast<ABaseAIController>(OwnerComp.GetAIOwner());
    if (!AI || !AI->GetPawn() || !OwnerComp.GetBlackboardComponent()) return EBTNodeResult::Failed;

    AI->RefreshTarget();

    return EBTNodeResult::Succeeded;
}

FString UBTTask_EnemyAction::GetStaticDescription() const
{
    return StaticEnum<EEnemyAction>()->GetNameStringByValue(static_cast<int64>(Action));
}

EBTNodeResult::Type UBTTask_EnemyAction::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
    AAIController* AI = OwnerComp.GetAIOwner();
    ABaseEnemy* Enemy = AI ? Cast<ABaseEnemy>(AI->GetPawn()) : nullptr;
    UBlackboardComponent* Board = OwnerComp.GetBlackboardComponent();

    if (!Enemy || !Board) return EBTNodeResult::Failed;

    const EEnemyState State = Enemy->GetEnemyState();
    if (Action == EEnemyAction::Guard)
    {
        return State == EEnemyState::Idle && Enemy->GetIdleState() == EEnemyIdleState::Guard ? EBTNodeResult::Succeeded : EBTNodeResult::Failed;
    }

    if (Action == EEnemyAction::ReturnHome || Action == EEnemyAction::Patrol)
    {
        const bool bEligible = Action == EEnemyAction::ReturnHome ? State == EEnemyState::Returning :
            State == EEnemyState::Idle && Enemy->GetIdleState() == EEnemyIdleState::Patrol;

        if (!bEligible) return EBTNodeResult::Failed;

        Enemy->NavigateRoute();
        return EBTNodeResult::Succeeded;
    }

    if (State != EEnemyState::Combat || !IsValid(Board->GetValueAsObject(TargetKey))) return EBTNodeResult::Failed;

    if (Action == EEnemyAction::Charge)
    {
        AEnemyCharger* Charger = Cast<AEnemyCharger>(Enemy);
        if (!Charger) return EBTNodeResult::Failed;

        Charger->BeginChargeUp();

        return EBTNodeResult::Succeeded;
    }

    AEnemyThwacker* Thwacker = Cast<AEnemyThwacker>(Enemy);
    if (!Thwacker) return EBTNodeResult::Failed;

    const bool bStarted = Action == EEnemyAction::Chase ? Thwacker->ChaseTarget() :
        Thwacker->TryAttack(Action == EEnemyAction::Lob ? EThwackerState::Lob : EThwackerState::Melee);

    return bStarted ? EBTNodeResult::Succeeded : EBTNodeResult::Failed;
}
