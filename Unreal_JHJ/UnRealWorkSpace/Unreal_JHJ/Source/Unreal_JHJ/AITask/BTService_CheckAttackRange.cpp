// Fill out your copyright notice in the Description page of Project Settings.

#include "../AITask/BTService_CheckAttackRange.h"
#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"
UBTService_CheckAttackRange::UBTService_CheckAttackRange()
{
	this->NodeName = TEXT("Check Attack Range");

	// 서비스가 매 0.1초마다 실행되도록 설정
	this->Interval = 0.1f;

	// 대략 0.0초 ~0.2초 사이에서 랜덤하게 호출
	RandomDeviation = 0.1f;
}

void UBTService_CheckAttackRange::TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
	Super::TickNode(OwnerComp, NodeMemory, DeltaSeconds);

	AAIController* AIController = OwnerComp.GetAIOwner();

	if(nullptr == AIController)
	{
		return;
	}

	APawn* AIPawn = AIController->GetPawn();

	if(AIPawn == nullptr)
	{
		return;
	}

	UBlackboardComponent* BB = OwnerComp.GetBlackboardComponent();

	if (BB == nullptr)
	{
		return;
	}

	AActor* TargetActor = Cast<AActor>(BB->GetValueAsObject(TargetActorKey.SelectedKeyName));

	if(IsValid(TargetActor) == true)
	{
		// 타겟과 AI의 거리 계산
		float Distance = AIPawn->GetDistanceTo(TargetActor);
		float AttackRange = BB->GetValueAsFloat(AttackRangeKey.SelectedKeyName);

		// 공격 가능 여부 설정
		bool bIsAttack = Distance <= AttackRange;

		// 공격 가능 여부 블랙보드에 설정
		BB->SetValueAsBool(IsAttackKey.SelectedKeyName, bIsAttack);
	}
}
