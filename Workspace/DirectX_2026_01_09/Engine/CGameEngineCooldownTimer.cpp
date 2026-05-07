#include "pch.h"
#include "CGameEngineCooldownTimer.h"

USINGNAMESPACE(Engine)

CGameEngineCooldownTimer::CGameEngineCooldownTimer()
	: mAccTimer(0.0f)
	, mGoalTimer(0.0f)
{

}

CGameEngineCooldownTimer::~CGameEngineCooldownTimer()
{

}

void CGameEngineCooldownTimer::TimerInit(FLOAT _GoalTime)
{
	this->mAccTimer = 0.0f;
	this->mGoalTimer = _GoalTime;
}

HRESULT CGameEngineCooldownTimer::UpdateTime(FLOAT _DeltaTime)
{
	if (this->mGoalTimer <= 0.0f)
	{
		ERR_MSG_BOX("GoalTimer를 셋팅해주세요.");

		return E_FAIL;
	}

	this->mAccTimer += _DeltaTime;

	return S_OK;
}

bool CGameEngineCooldownTimer::IsReadyTime()
{
	if (mAccTimer >= mGoalTimer)
	{
		mAccTimer = 0.0f;  // ← 완전 리셋이 정답!
		return true;
	}

	return false;
}

bool CGameEngineCooldownTimer::IsFinish()
{
	if (mAccTimer >= mGoalTimer)
	{
		return true;
	}
	return false;
}
