// Fill out your copyright notice in the Description page of Project Settings.


#include "../ListenServerDemo/KDT4GameInstanceBase.h"

#include "Kismet/GameplayStatics.h"

void UKDT4GameInstanceBase::HostGame()
{
	// 이동하고싶은레벨이름?
	// 옵션

	FString Option = FString::Printf(TEXT("SL_Persistence?listen"));

	UGameplayStatics::OpenLevel(GetWorld(), FName(*Option));

	//UGameplayStatics::OpenLevel(GetWorld(), FName("SL_Persistence"));

	APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);

	if (nullptr != PC)
	{
		FInputModeGameAndUI InputMode;
		PC->SetInputMode(InputMode);
		PC->bShowMouseCursor = false;
	}
}

void UKDT4GameInstanceBase::JoinGame(FString IPAddress)
{
	//플레이어 컨트롤를 찾아온다.
	APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);

	if (nullptr != PC)
	{
		PC->ClientTravel(*IPAddress, TRAVEL_Absolute);

		FInputModeGameAndUI InputMode;
		PC->SetInputMode(InputMode);
		PC->bShowMouseCursor = false;

		UE_LOG(LogTemp, Log, TEXT("Joining game :: %s"), *IPAddress);
	}
}
