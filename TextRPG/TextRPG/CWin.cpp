#include "pch.h"
#include "CWin.h"

CWin* CWin::m_pInstance = nullptr;

void CWin::Create()
{
	assert(CWin::m_pInstance == nullptr);

	CWin::m_pInstance = new CWin();
#pragma message("////////////////////////////////// CWin Level 생성 완료.////////////////////////////////////////////")
}

CWin* CWin::Get()
{
	assert(CWin::m_pInstance != nullptr);

	return CWin::m_pInstance;
}

void CWin::Delete()
{
	SAFE_DELETE(CWin::m_pInstance)
}

CWin::CWin()
{

}

CWin::~CWin()
{

}
