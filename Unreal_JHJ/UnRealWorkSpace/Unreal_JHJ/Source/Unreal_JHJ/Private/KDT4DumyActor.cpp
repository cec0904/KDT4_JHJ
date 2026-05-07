// Fill out your copyright notice in the Description page of Project Settings.


#include "KDT4DumyActor.h"

#include "Components/BoxComponent.h"

// Sets default values
AKDT4DumyActor::AKDT4DumyActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	BoxCollision = CreateDefaultSubobject<UBoxComponent>("BoxCollision");
	BoxCollision->SetupAttachment(RootComponent);
	BoxCollision->SetBoxExtent(FVector(30.0f, 30.0f, 30.0f));
	BoxCollision->SetCollisionProfileName(TEXT("Enemy"));

	MaxHp = 100.0f;
	CurHp = MaxHp;

}

float AKDT4DumyActor::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
	Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);

	if (IsValid(GEngine))
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Cyan, FString::Printf(TEXT("Dumy::TakeDamage %f"), DamageAmount));
	}

	 CurHp -= DamageAmount;

	 OnUpdateHP.Broadcast();

	 if (CurHp <= 0.0f)
	 {
		 CurHp = 0.0f;
		 // Á×À½Ã³¸®
		 DumyName += TEXT(" (Dead)");
		 OnDumyDie.Broadcast();

		 //SetLifeSpan(2.0f);
	 }

	return DamageAmount;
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

