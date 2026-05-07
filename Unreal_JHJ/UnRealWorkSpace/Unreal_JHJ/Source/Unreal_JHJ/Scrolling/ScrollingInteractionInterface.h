// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "ScrollingInteractionInterface.generated.h"

// This class does not need to be modified.
// 엔진에서 사용하는 클래스
//구현할때 사용 안한다.
UINTERFACE(MinimalAPI)
class UScrollingInteractionInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
// 우리가 실제 사용할 클래스
// 인터페이스를 작성해준다. 
class UNREAL_JHJ_API IScrollingInteractionInterface
{
	GENERATED_BODY()

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
public:
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category="Interaction")
	void OnInteraction(AActor* Interactor);
};
