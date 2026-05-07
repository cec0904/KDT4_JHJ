#include "pch.h"
#include "CConsoleMgr.h"

CConsoleMgr* CConsoleMgr::m_pInstance = nullptr;

CConsoleMgr::CConsoleMgr()
{

}

CConsoleMgr::~CConsoleMgr()
{

}

void CConsoleMgr::Create()
{
	m_pInstance = new CConsoleMgr();
}

CConsoleMgr* CConsoleMgr::Get()
{
	assert(m_pInstance != nullptr);

	return m_pInstance;
}

void CConsoleMgr::Delete()
{
	SAFE_DELETE(m_pInstance);
}

void CConsoleMgr::Ready_Pause()
{
	::system("pause");
}

void CConsoleMgr::Ready_Clear()
{
	::system("cls");
}

void CConsoleMgr::Ready_Hide_Cursor(const bool& _bIsShowCursor)
{
	HANDLE out = GetStdHandle(STD_OUTPUT_HANDLE);
	CONSOLE_CURSOR_INFO conCursorInfo;
	GetConsoleCursorInfo(out, &conCursorInfo);

	conCursorInfo.bVisible = _bIsShowCursor;
	SetConsoleCursorInfo(out, &conCursorInfo);
}

