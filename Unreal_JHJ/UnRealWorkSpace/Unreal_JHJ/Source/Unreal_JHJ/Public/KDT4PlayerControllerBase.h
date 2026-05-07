// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "KDT4PlayerControllerBase.generated.h"

/**
 * 
 */
UCLASS()
class UNREAL_JHJ_API AKDT4PlayerControllerBase : public APlayerController
{
	GENERATED_BODY()

public:
	AKDT4PlayerControllerBase();

public:
	UPROPERTY(Replicated, EditAnywhere, BlueprintReadWrite, Category = "PlayerInfo")
	FName PlayerName = "";
	
protected:
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
};
