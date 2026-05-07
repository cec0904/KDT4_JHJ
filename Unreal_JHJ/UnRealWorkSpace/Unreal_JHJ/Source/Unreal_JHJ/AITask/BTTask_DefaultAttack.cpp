// Fill out your copyright notice in the Description page of Project Settings.


#include "../AITask/BTTask_DefaultAttack.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "AIController.h"
#include "../public/KDT4AICharacterBase.h"

UBTTask_DefaultAttack::UBTTask_DefaultAttack()
{
	NodeName = TEXT("DefaultAttack");


}

EBTNodeResult::Type UBTTask_DefaultAttack::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	Super::ExecuteTask(OwnerComp, NodeMemory);

	AAIController* AiController = OwnerComp.GetAIOwner();
	if (AiController)
	{
		AKDT4AICharacterBase* AICharacter = Cast<AKDT4AICharacterBase>(AiController->GetPawn());

		if (AICharacter)
		{
			AICharacter->Server_PlayerDefaultAttack();

			return EBTNodeResult::Succeeded;
		}
	}

	return EBTNodeResult::Failed;
}
