// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "UD3_AnimInstance.generated.h"

/**
 * 
 */
UCLASS()
class UNREAL_JHJ_API UUD3_AnimInstance : public UAnimInstance
{
	GENERATED_BODY()

public:
	virtual void NativeInitializeAnimation() override;

	virtual void NativeUpdateAnimation(float DeltaSeconds) override;

public:
	UPROPERTY(BlueprintReadWrite, Category = "Animation")
	TObjectPtr<ACharacter> m_PlayerCharacter;

	UPROPERTY(BlueprintReadWrite, Category = "Animation")
	float m_Speed;

	UPROPERTY(BlueprintReadWrite, Category = "Animation")
	float m_ForwardSpeed;

	UPROPERTY(BlueprintReadWrite, Category = "Animation")
	float m_RightSpeed;

public:
	////애님 노티파이
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Animation")
	void AnimNotify_AttackCheck();

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Animation")
	void AnimNotify_StepCheck();
	
};
