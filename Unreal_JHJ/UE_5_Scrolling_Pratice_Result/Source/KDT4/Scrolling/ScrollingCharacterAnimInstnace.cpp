// Fill out your copyright notice in the Description page of Project Settings.


#include "ScrollingCharacterAnimInstnace.h"

#include "GameFramework/Character.h"
#include "GameFramework/PawnMovementComponent.h"

void UScrollingCharacterAnimInstnace::NativeInitializeAnimation()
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

void UScrollingCharacterAnimInstnace::NativeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeUpdateAnimation(DeltaSeconds);

	if (!IsValid(PlayerCharacter))
	{
		PlayerCharacter = Cast<ACharacter>(TryGetPawnOwner());
	}

	//스피드 -> 무브먼트의 Velocity
	Speed = PlayerCharacter ? PlayerCharacter->GetVelocity().Size() : 0.f;

	// 공중(점프, 떨어짐) 여부 
	bIsInAir = PlayerCharacter ? PlayerCharacter->GetMovementComponent()->IsFalling() : false;
}

void UScrollingCharacterAnimInstnace::AnimNotify_LandEnd_Implementation()
{
	TryGetPawnOwner()->GetMovementComponent()->SetComponentTickEnabled(true);
}

void UScrollingCharacterAnimInstnace::AnimNotify_LandStart_Implementation()
{
	TryGetPawnOwner()->GetMovementComponent()->SetComponentTickEnabled(false);
}

void UScrollingCharacterAnimInstnace::AnimNotify_StepCheck_Implementation()
{
	UE_LOG(LogTemp, Log, TEXT("Step Check!!!!!!"));
}
