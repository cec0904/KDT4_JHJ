#include "pch.h"
#include "CPauseSystem.h"
#include <limits>

IMPLEMENT_SINGLETON(CPauseSystem)

CPauseSystem::CPauseSystem()
	: m_fPauseTimeRemaining(0.f)
{
}

CPauseSystem::~CPauseSystem()
{
}

void CPauseSystem::Update(float DeltaTime)
{
	// 남은 시간이 0보다 크면 시간을 감소시킴
	if (m_fPauseTimeRemaining > 0.f)
	{
		m_fPauseTimeRemaining -= DeltaTime;
	}
}

void CPauseSystem::PauseForDuration(float fDuration)
{
	// 여러 요청이 들어올 경우, 더 긴 시간으로 갱신
	if (fDuration > m_fPauseTimeRemaining)
	{
		m_fPauseTimeRemaining = fDuration;
	}
}

bool CPauseSystem::IsPaused() const
{
	return m_fPauseTimeRemaining > 0.f;
}

void CPauseSystem::Pause()
{
	m_fPauseTimeRemaining = std::numeric_limits<float>::max();
}

void Engine::CPauseSystem::Unpause()
{
	m_fPauseTimeRemaining = 0.f;
}
