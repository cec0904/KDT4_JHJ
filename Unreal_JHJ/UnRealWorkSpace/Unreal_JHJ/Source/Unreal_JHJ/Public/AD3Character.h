// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "AD3Character.generated.h"

UCLASS()
class UNREAL_JHJ_API AAD3Character : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AAD3Character();

public:

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "D3Component")
	class USpringArmComponent* m_SpringArm;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "D3DComponent")
	class UCameraComponent* m_Camera;

public:
	// Input
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	class UInputMappingContext* m_DefaultMappingContext;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	class UInputAction* JumpAction;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	class UInputAction* RotationAction;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	class UInputAction* MoveAction;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	class UInputAction* AttackAction;

	// Animation 몽타주
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	class UAnimMontage* AttackMontage;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	int32 AttackCombo = 0;

	// 장비

	// 검
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Equip")
	class UStaticMeshComponent* Sword;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Equip")
	class UStaticMeshComponent* Shield;
	// 방패


public:
	float FowardSpeed = 600.0f;
	float LeftSpeed = 300.0f;
	float RightSpeed = 300.0f;
	float BackwardSpeed = 200.0f;


protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

protected:
	void StartJump();
	void StopJump();

	void Rotation(const struct FInputActionValue& _Value);
	void Move(const struct FInputActionValue& _Value);

	void Attack();


public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

};
