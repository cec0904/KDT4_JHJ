// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/TextBlock.h"
#include "BaseTextWidget.generated.h"

/**
 * 
 */
UCLASS()
class KDT4_API UBaseTextWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	//텍스트블록 하나
	UPROPERTY(BlueprintReadWrite, meta = (BindWidget))
	UTextBlock* CountDownText;

	UFUNCTION()
	void CountDown(int32 CounDownTime);

};
