// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "D2InputCharacter.generated.h"

UCLASS()
class UNREAL_JHJ_API AD2InputCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AD2InputCharacter();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Components")
	class UStaticMeshComponent* m_CubeMesh;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "InputMappingContext")
	class UInputMappingContext* m_DefaultMappingContext;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	class UInputAction* m_JumpAction;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	class UInputAction* m_RotationAction;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	class UInputAction* m_MoveAction;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

protected:

	void StartJump();
	void StopJumping();

	void Rotation(const struct FInputActionValue& Value);
	void Move(const struct FInputActionValue& Value);

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

};
