// Fill out your copyright notice in the Description page of Project Settings.


#include "../Scrolling/ScrollingGameInstance.h"

int32 UScrollingGameInstance::BestScore(int32 NewScore)
{
	return PlayerScore > NewScore ? PlayerScore : NewScore ;
}
