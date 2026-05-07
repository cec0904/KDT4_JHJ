// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BTTask_FindPatrolPos.generated.h"

/**
 * 
 */
UCLASS()
class UNREAL_JHJ_API UBTTask_FindPatrolPos : public UBTTaskNode
{
	GENERATED_BODY()

public:
	UBTTask_FindPatrolPos();

	/// <summary>
	/// 태스크 실행 시 호출되는 함수
	/// </summary>
	/// <param name="OwnerComp"></param>
	/// <param name="NodeMemory"></param>
	/// <returns></returns>
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;


protected:
	//에디터 테스크 노드에서도 수정할수 있게 변수로 받아두면 좋다.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI")
	float SearchRadius = 1000.f;

	//어느 블랙보드에 데이터에 접근해서 사용할거니?
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI")
	FBlackboardKeySelector PatrolPosKey;
	
};
