#pragma once
#include <Engine/Engine_Defines.h>

/*
* 델타 타임이란?
* 프레임 간의 시간차이를 의미한다.
* FPS는 1초에 몇 번 화면이 갱신되었는가?
* 60FPS 1초에 화면 60번
* 60FPS 일때 1 프레임은 0.1666초 정도 된다.
*/

BEGIN(Engine)
class CTimer final
{
	DECLARE_SINGLETON(CTimer)
private:
	CTimer();
	virtual ~CTimer();

private:
	static LARGE_INTEGER m_Second;
	static LARGE_INTEGER m_Time;
	static FLOAT m_DeltaTime; // 델타타임

public:
	HRESULT Initialize();
	FLOAT Get_DeltaTime();
	FLOAT Update();
};
END

