// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ScrollingPlayerInfoWidgetBase.generated.h"

/**
 * 
 */
UCLASS()
class UNREAL_JHJ_API UScrollingPlayerInfoWidgetBase : public UUserWidget
{
	GENERATED_BODY()

public:
	UScrollingPlayerInfoWidgetBase(const FObjectInitializer& ObjectInitializer);

	//텍스트 블록
	// 스코어 출력용 텍스트 블록
	UPROPERTY(meta=(BindWidget))
	class UTextBlock* ScoreText;

	// 게임 시간 출력용 텍스트 블록 
	UPROPERTY(meta = (BindWidget))
	class UTextBlock* TimeText;

	//시간
	UPROPERTY(BlueprintReadOnly, Category = "Time")
	int32 TotalSecond = 0;

	UPROPERTY(BlueprintReadOnly, Category = "Time")
	int32 Minute = 0;

	UPROPERTY(BlueprintReadOnly, Category = "Time")
	int32 Second = 0;

	//시간을 구하는 타이머
	FTimerHandle TimeHandle;

	UFUNCTION()
	void CountTime();



};
