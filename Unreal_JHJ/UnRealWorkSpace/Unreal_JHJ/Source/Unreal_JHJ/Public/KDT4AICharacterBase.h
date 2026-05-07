// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "KDT4AICharacterBase.generated.h"

DECLARE_LOG_CATEGORY_EXTERN(KDT4AICharacterBase, Log, All);

UCLASS()
class UNREAL_JHJ_API AKDT4AICharacterBase : public ACharacter
{
	GENERATED_BODY()

	//언리얼에서는 탐지를 해주는 컴포넌트가 크게 2가지 있다.
	// 1. 폰 센싱 2. AI 퍼셉션
	// 폰 센싱 컴포넌트
	// 무언가 보였다. 무언가 들렸다. 정도 단순한 기능

	// AI 퍼셉션
	// 보이는거, 듣는거, 추가적으로 팀 구분 가능하고, 더 많은 데이터를 제공한다.



public:
	// Sets default values for this character's properties
	AKDT4AICharacterBase();

public:
	//폰센싱 컴포넌트
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "AI")
	TObjectPtr<class UPawnSensingComponent> SensingComponent;

	// 시야 감지 시 호출해줄 함수
	UFUNCTION()
	void OnSeePawn(APawn* SeenPawn);

	// 애니메이션 몽타주
	// 기본 공격 몽타주 (애니메이션)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI")
	TObjectPtr<class UAnimMontage> DefaultAttackMontage;

	// 공격 애니메이션 호출
	UFUNCTION(Server, Reliable, BlueprintCallable, Category = "AI")
	void Server_PlayerDefaultAttack();

	// 서버에서 공격 타이밍	에 맞춰서 멀티	캐스트를 호출
	UFUNCTION(NetMulticast, Reliable, BlueprintCallable, Category = "AI")
	void MultiCast_PlayerDefaultAttack();


	// AI 스테이터스
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI")
	float MaxHP;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI")
	float CurrentHP;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI")
	bool bIsDie = false;



protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	// TakeDamage 함수 재정의
	virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser) override;


	// 서버에서 공격 타이밍	에 맞춰서 멀티	캐스트를 호출
	UFUNCTION(NetMulticast, Reliable, BlueprintCallable, Category = "AI")
	void MultiCast_DieEffect();
};
