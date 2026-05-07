// Fill out your copyright notice in the Description page of Project Settings.


#include "../Public/KDT4AnimInstanceBase.h"

#include "KDT4FPPCharacterBase.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"

#include "Kismet/KismetSystemLibrary.h"


void UKDT4AnimInstanceBase::NativeInitializeAnimation()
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


void UKDT4AnimInstanceBase::NativeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeUpdateAnimation(DeltaSeconds);

	if (!IsValid(PlayerCharacter))
	{
		PlayerCharacter = Cast<ACharacter>(TryGetPawnOwner());
	}

	//스피드 -> 무브먼트의 Velocity
	Speed = PlayerCharacter ? PlayerCharacter->GetVelocity().Size() : 0.f;


	//내적을 사용하여 전방과 측면 속도를 계산할 것이다!!
	// Forward 정면 속도
	ForwardSpeed = PlayerCharacter ? FVector::DotProduct(PlayerCharacter->GetVelocity(), PlayerCharacter->GetActorForwardVector()) : 0;

	//옆으로 이동하는 스피드 
	RightSpeed = PlayerCharacter ? FVector::DotProduct(PlayerCharacter->GetVelocity(), PlayerCharacter->GetActorRightVector()) : 0;

	// 공중(점프, 떨어짐) 여부 
	bIsInAir = PlayerCharacter ? PlayerCharacter->GetMovementComponent()->IsFalling() : false;

}

void UKDT4AnimInstanceBase::AnimNotify_EndReload_Implementation()
{
	UE_LOG(LogTemp, Log, TEXT("End Reload!!!!!!"));

	AKDT4FPPCharacterBase* Player = Cast<AKDT4FPPCharacterBase>(TryGetPawnOwner());

	if (IsValid(Player))
	{
		Player->EndReload();
	}

}

void UKDT4AnimInstanceBase::AnimNotify_AttackCheck_Implementation()
{
	UE_LOG(LogTemp, Log, TEXT("Attack Check!!!!!!"));


	if (IsValid(PlayerCharacter))
	{

		//언리얼의 배열!!!!
		TArray<AActor*> ActorsIgnore;
		ActorsIgnore.Add(PlayerCharacter);

		TArray<FHitResult> OutHits;

		UKismetSystemLibrary::BoxTraceMultiByProfile(
			GetWorld(),
			PlayerCharacter->GetActorLocation(),
			PlayerCharacter->GetActorLocation() + PlayerCharacter->GetActorForwardVector() * 300.f,
			FVector(30.f, 30.f, 30.f),
			PlayerCharacter->GetActorRotation(),
			TEXT("PlayerAttack"),
			false,
			ActorsIgnore,
			EDrawDebugTrace::ForDuration,
			OutHits,
			true);


		for (const FHitResult& HitResult : OutHits)
		{
			FString string = HitResult.HitObjectHandle.GetFName().ToString();
			UE_LOG(LogTemp, Log, TEXT("Hit Result :: %s"), *string);

			AActor* HitActor = HitResult.GetActor();
			//충돌했네 ? 충돌한 녀석한테 대미지를 준다.
			//언리얼이 기본을 제공해주는 대미지 함수
			// 대미지를 주는? 입히는 함수이다.
			UGameplayStatics::ApplyDamage(HitActor, 10, TryGetPawnOwner()->GetController(), TryGetPawnOwner(), UDamageType::StaticClass());

			//	virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator, AActor* DamageCauser) override;
		}

	}



}

void UKDT4AnimInstanceBase::AnimNotify_StepCheck_Implementation()
{
}

