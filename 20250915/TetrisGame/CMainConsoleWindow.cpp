#include "pch.h"
#include "CMainConsoleWindow.h"
#include "CMainGame.h"

#include "CConsoleMgr.h"
#include "CTime.h"
CMainConsoleWindow* CMainConsoleWindow::m_pInstance = NULL;

CMainConsoleWindow::CMainConsoleWindow()
{

}

CMainConsoleWindow::~CMainConsoleWindow()
{
	CMainConsoleWindow::Free();
}

void CMainConsoleWindow::Create()
{
	m_pInstance = new CMainConsoleWindow();
}

CMainConsoleWindow* CMainConsoleWindow::Get()
{
	assert(m_pInstance != nullptr);

	return m_pInstance;
}

void CMainConsoleWindow::Delete()
{
	SAFE_DELETE(m_pInstance);
}

void CMainConsoleWindow::Run()
{
	CMainConsoleWindow::Initialize();

	while (bIsSystemLoop == TRUE)
	{
		CConsoleMgr::Get()->Ready_Clear();
		CMainGame::Get()->Update();
		CMainGame::Get()->Render();
		CTime::Get()->Ready_Delay_Time(1000);
	}
}

void CMainConsoleWindow::Initialize()
{

	CMainGame::Create();
	CConsoleMgr::Create();
	CTime::Create();

	CMainConsoleWindow::Get()->SetIsSystemLoop(TRUE);
	CConsoleMgr::Get()->Ready_Hide_Cursor(TRUE);
	CMainGame::Get()->Initialize();
}

void CMainConsoleWindow::Free()
{
	CMainGame::Delete();
	CConsoleMgr::Delete();
	CTime::Delete();
}
