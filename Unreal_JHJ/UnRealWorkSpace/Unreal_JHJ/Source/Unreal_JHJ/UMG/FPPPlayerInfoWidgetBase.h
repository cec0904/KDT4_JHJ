// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "FPPPlayerInfoWidgetBase.generated.h"

/**
 * 
 */
UCLASS()
class UNREAL_JHJ_API UFPPPlayerInfoWidgetBase : public UUserWidget
{
	GENERATED_BODY()

public:
	// 텍스트 블록 (이름)
	UPROPERTY(BlueprintReadWrite, meta = (BindWidget))
	TObjectPtr<class UTextBlock> UserName;

	// 텍스트 블록 (체력)
	UPROPERTY(BlueprintReadWrite, meta = (BindWidget))
	TObjectPtr<class UTextBlock> UserHp;

};
