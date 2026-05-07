// Fill out your copyright notice in the Description page of Project Settings.


#include "../Interaction/CCoin.h"

// Sets default values
ACCoin::ACCoin()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void ACCoin::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ACCoin::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

