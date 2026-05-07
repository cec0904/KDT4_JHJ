#include "pch.h"
#include "CTimer.h"

USINGNAMESPACE(Engine)

LARGE_INTEGER CTimer::m_Second;
LARGE_INTEGER CTimer::m_Time;
FLOAT CTimer::m_DeltaTime; // 델타타임

IMPLEMENT_SINGLETON(CTimer)

CTimer::CTimer()
{

}

CTimer::~CTimer()
{

}

HRESULT CTimer::Initialize()
{
	BOOL Result = FALSE;

	// 시작할 때 초기 시간 값을 가져온다.
	// 즉 CPU의 진동수를 가져온다.
	Result = QueryPerformanceFrequency(&m_Second); // 초당 몇 프레임 수를 얻어온다.

	// 누적된 카운트를 가져온다.
	Result = QueryPerformanceCounter(&m_Time); // 현재 시간을 가져온다. (현재동안의 카운트 수를 가져온다.)

	if (FALSE == Result)
	{
		ERR_MSG_BOX("타이머 시간 계산에 실패했습니다.");

		return E_FAIL;
	}

	OutputDebugStringW(L"----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- \r ");
	OutputDebugStringW(L"                                                                    Timer Init() Sucess! \r ");
	OutputDebugStringW(L"----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- \r ");

	return S_OK;
}



FLOAT CTimer::Update()
{
	LARGE_INTEGER time = {};
	QueryPerformanceCounter(&time); // 현재 시간을 얻어온다.

	// (현재 프레임 카운트 - 이전 프레임 카운트) / 초당 카운트 수 
	//  105                     100               100(1초동안 100번)
	// 5 : X초 : 100 : 1초 
	// (time.QuadPart - mTime.QuadPart) : mDeltaTime = mSecond : 1;
	// mDeltaTime * mSecond = (time.QuadPart - mTime.QuadPart)
	// mDeltaTime = (time.QuadPart - mTime.QuadPart) / mSecond
	m_DeltaTime = (time.QuadPart - m_Time.QuadPart) / (FLOAT)m_Second.QuadPart;

	m_Time = time;

	return m_DeltaTime;
}

FLOAT CTimer::Get_DeltaTime()
{
	return m_DeltaTime;
}
