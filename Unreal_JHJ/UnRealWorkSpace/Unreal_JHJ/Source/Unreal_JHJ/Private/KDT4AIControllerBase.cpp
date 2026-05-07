// Fill out your copyright notice in the Description page of Project Settings.


#include "KDT4AIControllerBase.h"

#include "UObject/ConstructorHelpers.h"
#include "Net/UnrealNetwork.h"

#include "BehaviorTree/BlackboardComponent.h"
#include "BehaviorTree/BehaviorTree.h"
#include "BehaviorTree/BehaviorTreeComponent.h"



AKDT4AIControllerBase::AKDT4AIControllerBase()
	: AttackRange(300.f)
	, AttackDamage(10.f)
	, IsAttack(false)
{
	// 불러오기
	// /Game/FPP/AI/BT_FPPAI.BT_FPPAI
	static ConstructorHelpers::FObjectFinder<UBehaviorTree> BTAsset(TEXT("/Game/FPP/AI/BT_FPPAI.BT_FPPAI"));

	if (true == BTAsset.Succeeded())
	{
		UE_LOG(LogTemp, Warning, TEXT("Succeeded Load BT Asset"));
		BT = BTAsset.Object;
	}
}

void AKDT4AIControllerBase::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

	if (true == IsValid(BT))
	{
		// 비헤비어 트리 실행
		// 따로 블랙 보드는 지정을 안해줘도 됨.
		//UE_LOG(LogTemp, Warning, TEXT("Run Behavior Tree"));
		RunBehaviorTree(BT);

		// 해당 행동트리가 가지고 있는 블랙보드에다가 데이터를 넣어준다.
		UBlackboardComponent* BB = GetBlackboardComponent();

		if (BB)
		{
			BB->SetValueAsFloat(TEXT("AttackRange"), AttackRange);
			BB->SetValueAsFloat(TEXT("AttackDamage"), AttackDamage);
			BB->SetValueAsBool(TEXT("IsAttack"), IsAttack);
		}
	}
}

void AKDT4AIControllerBase::OnUnPossess()
{
	// 빙의가 해제되면 비헤비어 트리 중지
	UBehaviorTreeComponent* BTComponent = Cast<UBehaviorTreeComponent>(BrainComponent);

	if (nullptr != BTComponent)
	{
		BTComponent->StopTree();
	}

	Super::OnUnPossess();
}

void AKDT4AIControllerBase::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);


	DOREPLIFETIME(AKDT4AIControllerBase, IsAttack);
}

