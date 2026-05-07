// Fill out your copyright notice in the Description page of Project Settings.


#include "../Scrolling/ScrollingInteractionActor.h"

// Sets default values
AScrollingInteractionActor::AScrollingInteractionActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void AScrollingInteractionActor::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AScrollingInteractionActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AScrollingInteractionActor::OnInteraction_Implementation(AActor* Interactor)
{
	IScrollingInteractionInterface::OnInteraction_Implementation(Interactor);

	UE_LOG(LogTemp, Log, TEXT("Interaction occurred with %s"), *Interactor->GetName());

}

