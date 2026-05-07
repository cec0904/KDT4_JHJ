// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "D2InputCharacter.generated.h"

UCLASS()
class KDT4_API AD2InputCharacter : public ACharacter
{
	GENERATED_BODY()

	//캐릭터는
	//루트 : 캡슐 컴포넌트
	// 화살표 컴포넌트
	// 스케레탈 메쉬 컴포넌트

	//액터컴포넌트
	// 캐릭터 무브먼트 컴포넌트

public:
	// Sets default values for this character's properties
	AD2InputCharacter();

	//사각형 메시를 사용할 스테틱 메시 컴포넌트
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Components")
	class UStaticMeshComponent* CubeMesh;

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



protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	void StartJump();
	void StopJump();

	void Rotation(const struct FInputActionValue& Value);
	void Move(const struct FInputActionValue& Value);
	

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	// 입력을 초기화 해주는 시점 함수 
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

};
