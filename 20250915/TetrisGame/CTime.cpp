#include "pch.h"
#include "CTime.h"

CTime* CTime::m_pInstance = nullptr;

CTime::CTime()
{
}

CTime::~CTime()
{
}

void CTime::Create()
{
	m_pInstance = new CTime();
}

CTime* CTime::Get()
{
	assert(m_pInstance != nullptr);

	return m_pInstance;
}

void CTime::Delete()
{
	SAFE_DELETE(m_pInstance);
}

void CTime::Ready_Delay_Time(const INT& _iTimeValue)
{
	::Sleep(_iTimeValue);
}
