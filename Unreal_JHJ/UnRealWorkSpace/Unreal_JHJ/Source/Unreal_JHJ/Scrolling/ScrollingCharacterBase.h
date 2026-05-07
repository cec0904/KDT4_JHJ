// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "../Scrolling/ScrollingInteractionInterface.h"
#include "GameFramework/Character.h"
#include "ScrollingCharacterBase.generated.h"

DECLARE_LOG_CATEGORY_EXTERN(ScrollingChar, Log, All);


UCLASS()
class UNREAL_JHJ_API AScrollingCharacterBase : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AScrollingCharacterBase();

	UPROPERTY(EditAnywhere)
	class USpringArmComponent* SpringArmComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Components")
	class UCameraComponent* CameraComponent;


	//Input
	//인풋 맵핑 컨택스트 IMC
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	class UInputMappingContext* DefaultMappingContext;

	//InputAction
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	class UInputAction* JumpAction;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	class UInputAction* MoveAction;


	//모듈캐릭터
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Modules")
	class USkeletalMeshComponent* SK_Face1;

	UPROPERTY(EditAnywhere,BlueprintReadWrite, Category="Modules")
	class USkeletalMeshComponent* SK_Face2;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Modules")
	class USkeletalMeshComponent* SK_Face3;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Modules")
	class USkeletalMeshComponent* SK_Face4;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Modules")
	class USkeletalMeshComponent* SK_Upper;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Modules")
	class USkeletalMeshComponent* SK_Down;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Modules")
	class USkeletalMeshComponent* SK_Foot;



	//플레이어 스코어
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Score")
	int32 PlayerScore = 0;


protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;


	void StartJump();
	void StopJump();

	void Move(const struct FInputActionValue& Value);


public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	//beginOverlap
	UFUNCTION()
	void OnBeginOverlap(class UPrimitiveComponent* OverlappedComp, class AActor* OtherActor, class UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION(BlueprintCallable)
	void AddScore(int32 Score);

};
