// Fill out your copyright notice in the Description page of Project Settings.


#include "../UMG/ScrollingPlayerInfoWidgetBase.h"

#include "Components/TextBlock.h"

UScrollingPlayerInfoWidgetBase::UScrollingPlayerInfoWidgetBase(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	//위젯에서는 GetWoldTimerManger 바로 사용 불가
	// GetWorld() 통해서 호출해줘야한다.
	UWorld* World = GetWorld();

	if (IsValid(World))
	{
		World->GetTimerManager().SetTimer(TimeHandle, this, &UScrollingPlayerInfoWidgetBase::CountTime, 1.f, true);
	}

	
	
}

void UScrollingPlayerInfoWidgetBase::CountTime()
{
	++TotalSecond;

	//분 계산하기
	Minute = TotalSecond / 60;
	//초계산 하기 
	Second = TotalSecond % 60;

	//TimeText 이 있니?
	if (IsValid(TimeText))
	{
		// 00:00 분:초
		FString Time = FString::Printf(TEXT("%02d:%02d"), Minute, Second);

		UE_LOG(LogTemp, Log, TEXT("Time: %s"), *Time);

		// Fstring -> FText로 형변환 해서 사용해라 
		TimeText->SetText(FText::FromString(Time));
	}
}
