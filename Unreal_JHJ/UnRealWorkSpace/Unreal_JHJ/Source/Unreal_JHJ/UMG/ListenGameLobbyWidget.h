// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ListenGameLobbyWidget.generated.h"

/**
 * 
 */
UCLASS()
class UNREAL_JHJ_API UListenGameLobbyWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	// UserWidget용 생성 초기화 함수 
	virtual void NativeConstruct() override;

public:
	// Host BTN
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (BindWidget))
	class UButton* HostButton;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (BindWidget))
	class UButton* JoinButton;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (BindWidget))
	class UEditableText* IPAdressText;

	//클릭시 이벤트
	UFUNCTION()
	void OnHostButtonClick();

	UFUNCTION()
	void OnJoinButtonClick();
	
};
