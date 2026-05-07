// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "D1BoxActor.generated.h"

UCLASS()
class KDT4_API AD1BoxActor : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AD1BoxActor();

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="MyComponents")
	class UStaticMeshComponent* BoxMeshComponent;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
