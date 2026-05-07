// Fill out your copyright notice in the Description page of Project Settings.


#include "KDT4DumyActor.h"

#include "Components/BoxComponent.h"

// Sets default values
AKDT4DumyActor::AKDT4DumyActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	//박스 콜리전 생성
	BoxCollision = CreateDefaultSubobject<UBoxComponent>("BoxCollision");
	BoxCollision->SetupAttachment(RootComponent);
	BoxCollision->SetBoxExtent(FVector(30.f, 30.f, 50.f));
	BoxCollision->SetCollisionProfileName(TEXT("Enemy"));


	MaxHP = 100.f;
	CurHP = MaxHP;
}

// Called when the game starts or when spawned
void AKDT4DumyActor::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AKDT4DumyActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

float AKDT4DumyActor::TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent,
	class AController* EventInstigator, AActor* DamageCauser)
{
	Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);

	GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Cyan, FString::Printf(TEXT("Dumy::TakeDamage %f"), DamageAmount));

	CurHP -= DamageAmount;

	OnUpdateHP.Broadcast();

	if (CurHP <= 0.f)
	{
		CurHP = 0.f;
		DumyName = "Die";
		OnDumyDie.Broadcast();

		//SetLifeSpan(2.f);
	}


	return DamageAmount;
}
