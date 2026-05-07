// Fill out your copyright notice in the Description page of Project Settings.


#include "D1BoxActor.h"

// Sets default values
AD1BoxActor::AD1BoxActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	BoxMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BoxMeshComponent"));
	RootComponent = BoxMeshComponent;
	BoxMeshComponent->SetRelativeScale3D(FVector(3.f, 3.f, 3.f));

}

// Called when the game starts or when spawned
void AD1BoxActor::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AD1BoxActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

