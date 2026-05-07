#include "pch.h"
#include "CCupHeadGameDataBase.h"

USINGNAMESPACE(Engine)
USINGNAMESPACE(Client)

CCupHeadGameDataBase CCupHeadGameDataBase::DataAcess = {};

CCupHeadGameDataBase::CCupHeadGameDataBase() 
{

}

CCupHeadGameDataBase::~CCupHeadGameDataBase() 
{

}

bool CCupHeadGameDataBase::SetDataBaseReset()
{
	bIsPotatoClear = false;
	bIsOnionClear = false;
	bIsCarrotClear = false;
	bCFarmLevelClear = false;

	bCDragonPhase1Clear = false;
	bCDragonPhase2Clear = false;
	bCDragonLevelClear = false;

	
	iClearCount = 0;

	bIsKnockOut = false;
	bIsYouDied = false;

	EnterFarmPlayerPos = { 0.0f, 0.0f, 0.0f};
	EnterDragonPlayerPos = {0.0f, 0.0f, 0.0f};

	return true;
}

bool CCupHeadGameDataBase::SetDataBaseReadyReset()
{
	this->bIsReady = false;

	return true;
}

bool CCupHeadGameDataBase::SetDataBaseKnockOutReset()
{
	this->bIsKnockOut = false;

	return true;
}

bool CCupHeadGameDataBase::SetDataBaseYouDiedReset()
{
	this->bIsYouDied = false;

	return true;
}

const int& CCupHeadGameDataBase::GetClearCount()
{
	return iClearCount;
}

void CCupHeadGameDataBase::SetClearCount(const int& _Count)
{
	this->iClearCount = _Count;
}

void CCupHeadGameDataBase::AddClearCount(const int& _AddCount)
{
	this->iClearCount = (iClearCount + _AddCount);
}

