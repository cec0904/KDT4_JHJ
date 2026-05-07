// Fill out your copyright notice in the Description page of Project Settings.


#include "../AITask/BTTask_FindPatrolPos.h"

#include "AIController.h"
#include "NavigationSystem.h"
#include "BehaviorTree/BlackboardComponent.h"

UBTTask_FindPatrolPos::UBTTask_FindPatrolPos()
{
	this->NodeName = TEXT("Find Random Patrol Pos");
}

EBTNodeResult::Type UBTTask_FindPatrolPos::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	Super::ExecuteTask(OwnerComp, NodeMemory);

	// AI 컨트롤러와 AI캐락터	가져오기
	AAIController* AIController = OwnerComp.GetAIOwner();
	APawn* AIPawn = AIController != nullptr ? AIController->GetPawn() : nullptr;

	if (nullptr == AIPawn)
	{
		return EBTNodeResult::Failed;
	}

	//현재 AI의 위치값
	FVector OriginPos = AIPawn->GetActorLocation();

	//네비게이션에서 다음 위치값을 찾아와야한다.
	// 네비게이션을 관리하는 매니져에선 현재 이 AI가 바인드 되고 있는 네비메시를 알려줘 요청할것이다. 
	UNavigationSystemV1* NaviSystem = UNavigationSystemV1::GetCurrent(GetWorld());

	if (nullptr == NaviSystem)
	{
		return EBTNodeResult::Failed;
	}

	FNavLocation NextPatrolPos;

	if (true == NaviSystem->GetRandomPointInNavigableRadius(OriginPos, SearchRadius, NextPatrolPos))
	{
		OwnerComp.GetBlackboardComponent()->SetValueAsVector(PatrolPosKey.SelectedKeyName, NextPatrolPos.Location);

		return EBTNodeResult::Succeeded;
	}

	return EBTNodeResult::Failed;
}