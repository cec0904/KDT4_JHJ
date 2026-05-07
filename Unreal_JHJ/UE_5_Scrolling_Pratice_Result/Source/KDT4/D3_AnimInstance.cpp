// Fill out your copyright notice in the Description page of Project Settings.


#include "D3_AnimInstance.h"
#include "GameFramework/Character.h"
//#include "GameFramework/PawnMovementComponent.h"
#include "GameFramework/CharacterMovementComponent.h"


void UD3_AnimInstance::NativeInitializeAnimation()
{
	Super::NativeInitializeAnimation();

	//애니메이션에서 캐릭터를 가져오는 방법은
	APawn* OwnerPawn = TryGetPawnOwner();

	if (IsValid(OwnerPawn))
	{
		//애니메이션을 가지고있는 폰을 가져오고 
		PlayerCharacter = Cast<ACharacter>(OwnerPawn);
	}

}


void UD3_AnimInstance::NativeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeUpdateAnimation(DeltaSeconds);

	if (!IsValid(PlayerCharacter))
	{
		PlayerCharacter = Cast<ACharacter>(TryGetPawnOwner());
	}

	//스피드 -> 무브먼트의 Velocity
	Speed = PlayerCharacter? PlayerCharacter->GetVelocity().Size() : 0.f;


	//내적을 사용하여 전방과 측면 속도를 계산할 것이다!!
	// Forward 정면 속도
	ForwardSpeed = PlayerCharacter ? FVector::DotProduct(PlayerCharacter->GetVelocity(), PlayerCharacter->GetActorForwardVector()) : 0;

	//옆으로 이동하는 스피드 
	RightSpeed = PlayerCharacter? FVector::DotProduct(PlayerCharacter->GetVelocity(), PlayerCharacter->GetActorRightVector()) : 0;

	// 공중(점프, 떨어짐) 여부 
	bIsInAir = PlayerCharacter? PlayerCharacter->GetMovementComponent()->IsFalling() : false;

}

void UD3_AnimInstance::AnimNotify_AttackCheck_Implementation()
{
	UE_LOG(LogTemp, Log, TEXT("Attack Check!!!!!!"));
}

void UD3_AnimInstance::AnimNotify_StepCheck_Implementation()
{
}
