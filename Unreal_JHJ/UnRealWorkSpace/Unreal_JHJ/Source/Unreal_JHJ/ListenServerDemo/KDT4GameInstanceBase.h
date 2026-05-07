// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "KDT4GameInstanceBase.generated.h"

/**
 * 
 */
UCLASS()
class UNREAL_JHJ_API UKDT4GameInstanceBase : public UGameInstance
{
	GENERATED_BODY()

public:
	// 서버 열기
	UFUNCTION(BlueprintCallable, Category = "Listen")
	void HostGame();

	// 서버 참가
	UFUNCTION(BlueprintCallable, Category = "Listen")
	void JoinGame(FString IPAddress);
};
