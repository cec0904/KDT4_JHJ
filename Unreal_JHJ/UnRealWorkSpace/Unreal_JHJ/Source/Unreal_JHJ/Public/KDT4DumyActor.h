// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "KDT4DumyActor.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnUpdateHP);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnDumyDie);

UCLASS()
class UNREAL_JHJ_API AKDT4DumyActor : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AKDT4DumyActor();

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Collision")
	TObjectPtr<class UBoxComponent> BoxCollision;

public:
	// ü��
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Info")
	float MaxHp = 100.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Info")
	float CurHp;

	// ���� �̸�
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Info")
	FString DumyName = TEXT("Dumy");


	UPROPERTY(EditAnywhere, BlueprintReadWrite, BlueprintAssignable, Category = "Event")
	FOnUpdateHP OnUpdateHP;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, BlueprintAssignable, Category = "Event")
	FOnDumyDie OnDumyDie;


	virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent
		, class AController* EventInstigator, AActor* DamageCauser) override;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
