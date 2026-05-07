// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "ScrollingGameInstance.generated.h"

/**
 * 
 */
UCLASS()
class UNREAL_JHJ_API UScrollingGameInstance : public UGameInstance
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Player")
	int32 PlayerScore;

	UFUNCTION(BlueprintCallable)
	int32 BestScore(int32 NewScore);


};
