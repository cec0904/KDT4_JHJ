// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "KDT4DumyActor.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnUpdateHP);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnDumyDie);

UCLASS()
class KDT4_API AKDT4DumyActor : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AKDT4DumyActor();

	//박스 콜리전
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Collisions")
	class UBoxComponent* BoxCollision;

	//체력
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Info")
	float MaxHP = 100.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Info")
	float CurHP;

	//더미 이름
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Info")
	FString DumyName = "Dumy";

	UPROPERTY(EditAnywhere, BlueprintReadWrite, BlueprintAssignable, Category = "Info")
	FOnUpdateHP OnUpdateHP;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, BlueprintAssignable, Category = "Info")
	FOnDumyDie OnDumyDie;


	//대미지 받기
	virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator, AActor* DamageCauser) override;


protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
