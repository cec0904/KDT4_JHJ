// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "ANewWorkBaseCharacter.generated.h"

DECLARE_LOG_CATEGORY_EXTERN(LogNetWorkSample, Log, All);


USTRUCT(BlueprintType)
struct FPlayerInfoState
{
	GENERATED_BODY()

	FPlayerInfoState()
	{
		Attack = 10.0f;
		AttackRange = 500.0f;
		Defense = 2.0f;
	}

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Info")
	float Attack;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Info")
	float AttackRange;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Info")
	float Defense;

};

UCLASS()
class UNREAL_JHJ_API AANewWorkBaseCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AANewWorkBaseCharacter();

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SpringArm")
	TObjectPtr<class USpringArmComponent> SpringArm;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera")
	TObjectPtr<class UCameraComponent> Camera;

	//Input
	//인풋 맵핑 컨택스트 IMC
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	TObjectPtr<class UInputMappingContext> DefaultMappingContext;

	//InputAction
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	TObjectPtr<class UInputAction> JumpAction;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	TObjectPtr<class UInputAction> RotationAction;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	TObjectPtr<class UInputAction> MoveAction;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	TObjectPtr<class UInputAction> AttackAction;

	//애니메이션 몽타주
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Montage")
	TObjectPtr<class UAnimMontage> AttackMontage;

	int32 AttackCombo = 0;

public:
	//언리얼 네트워크 예시
	// 리플리케이션
	// 리플리케이션 변수 등록 함수

	UPROPERTY(Replicated, EditAnywhere, BlueprintReadWrite, Category = "Status")
	float MaxHP;

	UPROPERTY(Replicated, EditAnywhere, BlueprintReadWrite, Category = "Status")
	float HP;

	UPROPERTY(Replicated, EditAnywhere, BlueprintReadWrite, Category = "Status", ReplicatedUsing = OnRep_MaxMP)
	// 이 값이 변경되었을때 실행될 함수 : OnRep_MaxMP
	float MaxMP;

	UPROPERTY(Replicated, EditAnywhere, BlueprintReadWrite, Category = "Status", ReplicatedUsing = OnRep_MP)
	// 이 값이 변경되었을때 실행될 함수 : OnRep_MP
	float MP;

	UPROPERTY(BlueprintReadWrite, Category = "State")
	FPlayerInfoState PlayerInfoState;



	UFUNCTION()
	void OnRep_MP();

	UFUNCTION()
	void OnRep_MaxMP();

public:
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

public:
	// RPC 함수에서 
	// 클라에서 서버로 호출하는 함수
	// WithValidation : 유효성 검사 함수
	// Reliable : 신뢰성 있는 전송 : 반드시 도착해야 하는 데이터에 사용
	// 서버에서 실행되는 함수
	UFUNCTION(Server, Reliable, WithValidation)
	void Server_RequestAttack();

	// 공격 성공하면 성공한 UI 띄어준다.
	UFUNCTION(Client, Reliable)
	void Client_Show_ShowHitUI();

	UFUNCTION(Client, Unreliable)
	void Client_DebugAttackLine(const FVector& Start, const FVector& End);

	// 멀티캐스르로 모든 클라이언트에 효과를 보여준다.
	UFUNCTION(NetMulticast, Unreliable)
	void MultiCast_Show_HitEffect();


	//캐릭터가 데미지 받는 함수
	virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator, AActor* DamageCauser) override;


protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

protected:
	void StartJump();
	void StopJump();

	void Rotation(const struct FInputActionValue& Value);
	void Move(const struct FInputActionValue& Value);
	void Attack();

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

};
