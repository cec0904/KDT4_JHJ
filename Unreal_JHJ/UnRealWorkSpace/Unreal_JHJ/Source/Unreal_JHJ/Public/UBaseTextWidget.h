// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "UBaseTextWidget.generated.h"

/**
 * 
 */
UCLASS()
class UNREAL_JHJ_API UUBaseTextWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	// 텍스트 블록
	UPROPERTY(BlueprintReadWrite, meta = (BindWidget))
	TObjectPtr<class UTextBlock> CountDownText;

public:
	UFUNCTION()
	void CountDown(int32 CountDownTime);

};
