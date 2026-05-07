// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "CTrooperMan.generated.h"

UCLASS()
class UNREAL_JHJ_API ACTrooperMan : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	ACTrooperMan();

public:
	//Component
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "D3")
	class USpringArmComponent* SpringArm;

	//FirstPersonCamera

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "D3")
	class UCameraComponent* Camera;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "D3", meta = (AllowPrivateAccess = "true"))
	class UCameraComponent* FirstPersonCamera;

	//Input
	//인풋 맵핑 컨택스트 IMC
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	class UInputMappingContext* DefaultMappingContext;

	//InputAction
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	class UInputAction* JumpAction;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	class UInputAction* RotationAction;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	class UInputAction* MoveAction;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	class UInputAction* AttackAction;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	class UInputAction* SkillAction;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	class UInputAction* SwitchCamAction;

	//애니메이션 몽타주
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Montage")
	class UAnimMontage* AttackMontage;

	//애니메이션 몽타주
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Montage")
	class UAnimMontage* ChargeAttackMontage;

	int32 AttackCombo = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "FlipFlop")
	bool FlipFlop = true;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	virtual void PostInitializeComponents() override;

public:
	void StartJump();
	void StopJump();

	void Rotation(const struct FInputActionValue& Value);
	void Move(const struct FInputActionValue& Value);

	void Attack();
	void ChargeAttack();

	void SwitchCam();

};


