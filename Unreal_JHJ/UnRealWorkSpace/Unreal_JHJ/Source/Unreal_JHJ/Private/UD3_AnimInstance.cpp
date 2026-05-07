#include "UD3_AnimInstance.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"

void UUD3_AnimInstance::NativeInitializeAnimation()
{
	Super::NativeInitializeAnimation();

	APawn* OwnerPawn = TryGetPawnOwner();

	if (true == IsValid(OwnerPawn))
	{
		m_PlayerCharacter = Cast<ACharacter>(OwnerPawn);
	}
}

void UUD3_AnimInstance::NativeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeUpdateAnimation(DeltaSeconds);

	if (false == IsValid(m_PlayerCharacter))
	{
		m_PlayerCharacter = Cast<ACharacter>(TryGetPawnOwner());
	}

	m_Speed = m_PlayerCharacter ? m_PlayerCharacter->GetVelocity().Size() : 0.0f;
}

void UUD3_AnimInstance::AnimNotify_AttackCheck_Implementation()
{
	UE_LOG(LogTemp, Log, TEXT("Attack Check!!!!!!"));
}
//
void UUD3_AnimInstance::AnimNotify_StepCheck_Implementation()
{
	UE_LOG(LogTemp, Log, TEXT("Step Check!!!!!!"));
}

