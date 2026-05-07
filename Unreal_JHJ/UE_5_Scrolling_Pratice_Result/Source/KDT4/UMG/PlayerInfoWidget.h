// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/TextBlock.h"
#include "Components/ProgressBar.h"
#include "PlayerInfoWidget.generated.h"

/**
 * 
 */
UCLASS()
class KDT4_API UPlayerInfoWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	// 텍스트 : 플레이어 점수를 출력
	UPROPERTY(BlueprintReadWrite, meta = (BindWidget))
	UTextBlock* PlayerScoreText;


	// 프로그래스바 : 플레이어 체력을 출력할것이다.
	UPROPERTY(BlueprintReadWrite, meta = (BindWidget))
	UProgressBar* PlayerHpBar;


	
};
