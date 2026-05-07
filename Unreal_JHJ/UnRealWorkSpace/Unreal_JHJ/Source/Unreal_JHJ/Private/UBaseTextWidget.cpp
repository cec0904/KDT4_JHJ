// Fill out your copyright notice in the Description page of Project Settings.


#include "UBaseTextWidget.h"
#include "Components/TextBlock.h"

void UUBaseTextWidget::CountDown(int32 CountDownTime)
{
	UE_LOG(LogTemp, Log, TEXT("Call DELEGATE: %d"), CountDownTime);
	CountDownText->SetText(FText::AsNumber(CountDownTime));
}
