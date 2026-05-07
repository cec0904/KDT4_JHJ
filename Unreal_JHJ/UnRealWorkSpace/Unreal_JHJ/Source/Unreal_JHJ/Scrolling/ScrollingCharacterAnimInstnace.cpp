// Fill out your copyright notice in the Description page of Project Settings.


#include "../Scrolling/ScrollingCharacterAnimInstnace.h"

#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PawnMovementComponent.h"
#include "../Public/KDT4AICharacterBase.h"
#include "../Public/KDT4AIControllerBase.h"

#include "Kismet/KismetSystemLibrary.h"
#include "Kismet/GameplayStatics.h"

DEFINE_LOG_CATEGORY(LogScrollingAnim);

#define CUSTOM_LOG(FMT, ...) GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Green, FString::Printf(TEXT(FMT), ##__VA_ARGS__)); UE_LOG(LogScrollingAnim, Warning, TEXT(FMT), ##__VA_ARGS__);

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

void UScrollingCharacterAnimInstnace::AnimNotify_DoMove_Implementation()
{
	if (!IsValid(PlayerCharacter))
	{
		ACharacter* Character = Cast<ACharacter>(TryGetPawnOwner());

		if (Character)
		{
			PlayerCharacter = Character;
		}
	}

	UCharacterMovementComponent* CM = Cast<UCharacterMovementComponent>(PlayerCharacter->GetMovementComponent());

	if (CM)
	{
		CM->MaxWalkSpeed = 600.0f;
	}
}

void UScrollingCharacterAnimInstnace::AnimNotify_DontMove_Implementation()
{
	if (!IsValid(PlayerCharacter))
	{
		ACharacter* Character = Cast<ACharacter>(TryGetPawnOwner());

		if (Character)
		{
			PlayerCharacter = Character;
		}
	}

	UCharacterMovementComponent* CM = Cast<UCharacterMovementComponent>(PlayerCharacter->GetMovementComponent());

	if (CM)
	{
		CM->MaxWalkSpeed = 0.0f;
	}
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

void UScrollingCharacterAnimInstnace::AnimNotify_DefaultAttack_Implementation()
{
	CUSTOM_LOG("Default Attack Notify - Server");

	AKDT4AICharacterBase* AICharacter = Cast<AKDT4AICharacterBase>(TryGetPawnOwner());
	AKDT4AIControllerBase* AIController = Cast<AKDT4AIControllerBase>(AICharacter->GetController());

	// 둘중 하나라도 없으면 종료
	if (!AICharacter || !AIController)
	{
		return;
	}

#if WITH_SERVER_CODE

	// 서버에서만 공격 처리
	if (AICharacter->HasAuthority())
	{
		// 서버이면
		CUSTOM_LOG("Default Attack Notify - Server");

		FVector Start = AICharacter->GetActorLocation();
		FVector End = Start + AICharacter->GetActorForwardVector() * AIController->AttackRange;
		FVector HalfSize = FVector(20.f, 20.f, 20.f);
		TArray<AActor*> ActorIgnores;
		ActorIgnores.Add(AICharacter);
		FHitResult HitResult;

		bool bIsHit = UKismetSystemLibrary::BoxTraceSingleByProfile(
			AICharacter->GetWorld(),
			Start,
			End,
			HalfSize,
			FRotator(0.f, 0.f, 0.f),
			FName(TEXT("EnemyAttack")),
			false,
			ActorIgnores,
			EDrawDebugTrace::ForDuration,
			HitResult,
			true);

		if (bIsHit)
		{
			// 데미지 주기
			UGameplayStatics::ApplyDamage(
				HitResult.GetActor(),
				AIController->AttackDamage,
				AIController,
				AICharacter,
				UDamageType::StaticClass()
			);
		}
	}
#else

#endif
	
	

}
