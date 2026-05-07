// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "ScrollingCharacterAnimInstnace.generated.h"


DECLARE_LOG_CATEGORY_EXTERN(LogScrollingAnim, Log, All);
/**
 * 
 */
UCLASS()
class UNREAL_JHJ_API UScrollingCharacterAnimInstnace : public UAnimInstance
{
	GENERATED_BODY()

public:
	// Actor에 BeginPlay에 해당하는 초기화 함수
	virtual void NativeInitializeAnimation() override;
	// Actor에 Tick에 해당하는 함수  매 프레임 업데이트 로직 구현 
	virtual void NativeUpdateAnimation(float DeltaSeconds) override;

protected:
	//플레이어는 대부분 ACharacter을 상속 받고있다
	//TObjectPtr : 오브젝트가 삭제되지 않게 레퍼런스(참조를 해서) 들고있는다. 
	UPROPERTY(BlueprintReadWrite, Category = "Aniamtion")
	TObjectPtr<ACharacter> PlayerCharacter;


	UPROPERTY(BlueprintReadOnly, Category = "Animation")
	float Speed;

	UPROPERTY(BlueprintReadOnly, Category = "Animation")
	bool bIsInAir;

public:

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Animation")
	void AnimNotify_StepCheck();

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Animation")
	void AnimNotify_LandStart();

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Animation")
	void AnimNotify_LandEnd();

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Animation")
	void AnimNotify_DontMove();

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Animation")
	void AnimNotify_DoMove();

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Animation")
	void AnimNotify_DefaultAttack();
};
