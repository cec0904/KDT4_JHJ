#pragma once
#include "Engine_Defines.h"

BEGIN(Engine)
class CPauseSystem
{
	DECLARE_SINGLETON(CPauseSystem)
private:
	CPauseSystem();
	virtual ~CPauseSystem();

private:
	float m_fPauseTimeRemaining = 0.0f;

public:
	// 매 프레임 CGameManager::Logic()에서 호출되어야 함
	void Update(float DeltaTime);

	// 지정된 시간(초) 동안 게임을 일시 정지시킵니다.
	void PauseForDuration(float fDuration);

	// 게임이 현재 일시 정지 상태인지 확인합니다.
	bool IsPaused() const;

	// 무기한 일시 정지/해제를 설정합니다. (예: 메뉴 열기)
	void Pause();

	void Unpause();

public:
	static bool mbIsPause;
};
END

