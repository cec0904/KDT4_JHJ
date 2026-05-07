// Fill out your copyright notice in the Description page of Project Settings.


#include "KDT4PlayerControllerBase.h"
#include "Net/UnrealNetwork.h"

AKDT4PlayerControllerBase::AKDT4PlayerControllerBase()
{
	TArray<FString> RandomNames = {
		TEXT("Alpha"),
		TEXT("Bravo"),
		TEXT("Charlie"),
		TEXT("Delta"),
		TEXT("Echo"),
		TEXT("Foxtrot"),
		TEXT("Golf"),
		TEXT("Hotel"),
		TEXT("India"),
		TEXT("Juliet")
	};
	
	int32 Index = FMath::RandRange(0, RandomNames.Num() - 1);
	FString RandomName = RandomNames[Index];

	this->PlayerName = FName(*RandomName);
}

void AKDT4PlayerControllerBase::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(AKDT4PlayerControllerBase, PlayerName);
}
