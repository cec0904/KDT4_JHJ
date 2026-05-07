// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "D3Character.generated.h"

UCLASS()
class KDT4_API AD3Character : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AD3Character();


	//Component
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="D3")
	class USpringArmComponent* SpringArm;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "D3")
	class UCameraComponent* Camera;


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

	//애니메이션 몽타주
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Montage")
	class UAnimMontage* AttackMontage;

	int32 AttackCombo = 0;

	//장비
	//검
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "EQ")
	class UStaticMeshComponent* Sword;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "EQ")
	class UStaticMeshComponent* Shield;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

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
