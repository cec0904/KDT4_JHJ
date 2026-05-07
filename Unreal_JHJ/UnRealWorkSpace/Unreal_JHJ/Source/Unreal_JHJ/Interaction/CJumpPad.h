// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "CJumpPad.generated.h"

// 델리게이트 선언
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnJumpPadCountDown, int32, CountDownTime);

UCLASS()
class UNREAL_JHJ_API ACJumpPad : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ACJumpPad();

	// 델리게이트 선언해줘야 한다.
	UPROPERTY()
	FOnJumpPadCountDown OnJumpPadCountDown;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "JumpPad")
	int32 CountDownTime = 5;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "JumpPad")
	int32 CurrentCountDownTime;

public:
	// 1. 플레이어가 닿으면 -> 비긴오버렙을 호출하여 -> 플레이어가 원하는 방향으로 싹김

	//  (UE5 표준) <-> 일반*를 대체하기 위해서 나온 포인터
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Components")
	TObjectPtr<class USkeletalMeshComponent> m_pSkeletalMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Components")
	TObjectPtr<class UBoxComponent> m_pCollisionBoxComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Components")
	TObjectPtr<class UWidgetComponent> WidgetComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "FVector")
	FVector m_LaunchVector;

	UFUNCTION()
	void OnBoxBeginOverlap(
		UPrimitiveComponent* OverlappedComponent,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult& SweepResult
	);

	UFUNCTION()
	void OnBoxEndOverlap(
		UPrimitiveComponent* OverlappedComponent,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex
	);

	UFUNCTION()
	void ResetCountDown();

private:
	// 타이머 핸들 
	FTimerHandle LaunchTimerHandle;

	// 1초 사운드 출력 타이머 핸들 
	FTimerHandle ClockTimerHandle;

	UPROPERTY(EditAnywhere, Category = "Sound")
	USoundBase* TickSound;

	// 발사할 캐릭터 들고있기
	UPROPERTY()
	ACharacter* LaunchCharacter;

	UFUNCTION()
	// 타이머가 호출해줄 함수
	void LaunchCharacterFunc();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
