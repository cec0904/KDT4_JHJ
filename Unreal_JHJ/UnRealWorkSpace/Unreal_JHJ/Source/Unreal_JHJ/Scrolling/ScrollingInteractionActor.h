// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "../Scrolling/ScrollingInteractionInterface.h"
#include "GameFramework/Actor.h"
#include "ScrollingInteractionActor.generated.h"

UCLASS()
class UNREAL_JHJ_API AScrollingInteractionActor : public AActor, public IScrollingInteractionInterface
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AScrollingInteractionActor();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	virtual void OnInteraction_Implementation(AActor* Interactor) override;

};
