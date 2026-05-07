// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "KDT4AIControllerBase.generated.h"

/**
 * 1. 생성자에서 사용할 BT(비헤비어 트리)를 가져오고,
 * 2. 빙의 되었을 때 사용할 BB(블랙보드)를 가져와서 초기화하고,
 * 3. 언리얼 
 */

UCLASS()
class UNREAL_JHJ_API AKDT4AIControllerBase : public AAIController
{
	GENERATED_BODY()

public:
	AKDT4AIControllerBase();

	// 빙의
	// 어떤 폰에 컨트롤러가 빙의 되었을 때 호출되는 함수
	virtual void OnPossess(APawn* InPawn) override;

	// 빙의 해제
	virtual void OnUnPossess() override;

	// AI 능력치들
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AIState")
	float AttackRange;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AIState")
	float AttackDamage;

	UPROPERTY(Replicated, EditAnywhere, BlueprintReadWrite, Category = "AIState")
	bool IsAttack;


protected:

	// 사용할 행동 트리
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "AI")
	TObjectPtr<class UBehaviorTree> BT;

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	
};
