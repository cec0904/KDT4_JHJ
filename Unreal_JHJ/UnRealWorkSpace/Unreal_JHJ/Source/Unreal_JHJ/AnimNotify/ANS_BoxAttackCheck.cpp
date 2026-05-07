// Fill out your copyright notice in the Description page of Project Settings.

#include "../AnimNotify/ANS_BoxAttackCheck.h"

#include "GameFramework/Character.h"
#include "Kismet/KismetSystemLibrary.h"
#include <Kismet/GameplayStatics.h>

void UANS_BoxAttackCheck::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float TotalDuration, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyBegin(MeshComp, Animation, TotalDuration, EventReference);

	HitActorList.Empty();
}

void UANS_BoxAttackCheck::NotifyTick(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, 
	float FrameDeltaTime, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyTick(MeshComp, Animation, FrameDeltaTime, EventReference);

	static float AccTime = 0.0f;
	AccTime += FrameDeltaTime;

	if (AccTime >= TickTime)
	{
		AccTime = 0;

		ACharacter* Owner = Cast<ACharacter>(MeshComp->GetOwner());

		if (!IsValid(Owner))
		{
			return;
		}


		//언리얼의 배열!!!!
		TArray<AActor*> ActorsIgnore;
		ActorsIgnore.Add(Owner);

		TArray<FHitResult> OutHits;

		UKismetSystemLibrary::BoxTraceMultiByProfile(
			MeshComp,
			Owner->GetActorLocation(),
			Owner->GetActorLocation() + Owner->GetActorForwardVector() * 300.f,
			FVector(30.f, 30.f, 30.f),
			Owner->GetActorRotation(),
			TEXT("PlayerAttack"),
			false,
			ActorsIgnore,
			EDrawDebugTrace::ForDuration,
			OutHits,
			true);


		for (const FHitResult& HitResult : OutHits)
		{
			AActor* HitActor = HitResult.GetActor();
			if (HitActor && !HitActorList.Contains(HitActor))
			{
				//충돌 확인
				HitActorList.Add(HitActor);

				FString string = HitActor->GetName();
				UE_LOG(LogTemp, Log, TEXT("Hit Result :: %s"), *string);

				//대미지를 주든 이펙트르 터트리든 하면 된다!!!
				GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Yellow, TEXT("Hit!!!!!!"));

				UGameplayStatics::ApplyDamage(
					HitActor,
					10.0f,
					Owner->GetController(),
					Owner,
					UDamageType::StaticClass());
			}
		}
	}
}

void UANS_BoxAttackCheck::NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation
	, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyEnd(MeshComp, Animation, EventReference);

	HitActorList.Empty();
}
