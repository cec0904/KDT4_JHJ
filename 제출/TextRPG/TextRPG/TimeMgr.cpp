#include "pch.h"
#include "TimeMgr.h"

TimeMgr* TimeMgr::m_pInstance;

TimeMgr::TimeMgr()
{

}

TimeMgr::~TimeMgr()
{

}

void TimeMgr::Create()
{
	assert(TimeMgr::m_pInstance == nullptr);

	TimeMgr::m_pInstance = new TimeMgr();
#pragma message("////////////////////////////////// TimerMgr 생성 완료.////////////////////////////////////////////")
}

TimeMgr* TimeMgr::Get()
{
	assert(TimeMgr::m_pInstance != nullptr);

	return TimeMgr::m_pInstance;
}

void TimeMgr::Delete()
{
	SAFE_DELETE(TimeMgr::m_pInstance);
}

void TimeMgr::Ready_Srand_Init()
{
	srand(static_cast<UINT>(time(NULL)));

}
