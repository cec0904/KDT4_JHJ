#pragma once

BEGIN(Engine)

class CGameEngineCooldownTimer
{
public:
	CGameEngineCooldownTimer();
	virtual ~CGameEngineCooldownTimer();

public:
	FLOAT mAccTimer = 0.0f;
	FLOAT mGoalTimer = 0.0f;

public:
	void TimerInit(FLOAT _GoalTime);
	HRESULT UpdateTime(FLOAT _DeltaTime);
	bool IsReadyTime();

	bool IsFinish();
};

END



