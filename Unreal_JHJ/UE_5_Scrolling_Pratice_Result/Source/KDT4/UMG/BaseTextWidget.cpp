// Fill out your copyright notice in the Description page of Project Settings.


#include "BaseTextWidget.h"

void UBaseTextWidget::CountDown(int32 CounDownTime)
{
	UE_LOG(LogTemp, Log, TEXT("Call!! DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam"));
	CountDownText->SetText(FText::AsNumber(CounDownTime));
}
