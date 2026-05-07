// Fill out your copyright notice in the Description page of Project Settings.


#include "../UMG/ListenGameLobbyWidget.h"

#include "../ListenServerDemo/KDT4GameInstanceBase.h"
#include "Components/Button.h"
#include "Components/EditableText.h"

void UListenGameLobbyWidget::NativeConstruct()
{
	Super::NativeConstruct();

	if (HostButton)
	{
		HostButton->OnClicked.AddDynamic(this, &UListenGameLobbyWidget::OnHostButtonClick);

	}

	if (JoinButton)
	{
		JoinButton->OnClicked.AddDynamic(this, &UListenGameLobbyWidget::OnJoinButtonClick);
	}


}

void UListenGameLobbyWidget::OnHostButtonClick()
{
	UE_LOG(LogTemp, Log, TEXT("ListenGame::HostButton Click"));

	UKDT4GameInstanceBase* GI = Cast<UKDT4GameInstanceBase>(GetGameInstance());
	if (GI)
	{
		GI->HostGame();
	}
}

void UListenGameLobbyWidget::OnJoinButtonClick()
{
	UE_LOG(LogTemp, Log, TEXT("ListenGame::JoinButton Click"));

	UKDT4GameInstanceBase* GI = Cast<UKDT4GameInstanceBase>(GetGameInstance());

	if (GI)
	{
		FString IP = IPAdressText->GetText().ToString();

		GI->JoinGame(IP);
	}


}