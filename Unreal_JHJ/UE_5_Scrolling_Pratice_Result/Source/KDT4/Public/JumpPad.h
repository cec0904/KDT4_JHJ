// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "JumpPad.generated.h"

//델리게이트 선언
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnJampPadCoundDown, int32, CountDownTime);

UCLASS()
class KDT4_API AJumpPad : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AJumpPad();

	//델리게이트 선언해줘야한다.
	UPROPERTY()
	FOnJampPadCoundDown OnJumpPadCountDown;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="JumpPad")
	int32 CountDownTime = 5;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "JumpPad")
	int32 CurrentCountDownTime;

public:
	// 플레이어가 점프패드에 올라가면
	// 콜리전이 충돌 검사하고 -> BeginOverlap 호출 -> 플레이어 캐릭터를 -> 원하는 방향으로 날려버린다. 

	// 메시
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Components")
	class USkeletalMeshComponent* Mesh;

	// 충돌체
	UPROPERTY(EditAnywhere ,BlueprintReadWrite, Category="Components")
	class UBoxComponent* BoxCollision;

	// 위젯 컴포넌트
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Components")
	class UWidgetComponent* WidgetComponent;


	// 날리고싶은 방향
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Components")
	FVector LaunchVector;


	//BeginOverlap
	UFUNCTION()
	void OnBoxBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	//EndOverlap
	UFUNCTION()
	void OnBoxEndOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);

	UFUNCTION()
	void ResetCountDown();
private:
	// 타이머 핸들 
	FTimerHandle LaunchTimerHandle;

	// 1초 사운드 출력 타이머 핸들 
	FTimerHandle ClockTimerHandle;

	UPROPERTY(EditAnywhere, Category="Sound")
	USoundBase* TickSound;

	// 발사할 캐릭터 들고있기
	UPROPERTY()
	ACharacter* LaunchCharacter;



	// 타이머가 호출해줄 함수
	void LaunchCharacterFunc();





protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
