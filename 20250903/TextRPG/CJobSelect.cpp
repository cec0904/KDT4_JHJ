#include "pch.h"
#include "CJobSelect.h"
#include "CConsoleMgr.h"

CJobSelect* CJobSelect::m_pInstance = nullptr;



CJobSelect::CJobSelect()
{

}

CJobSelect::~CJobSelect()
{
	
}

void CJobSelect::PrintDesc()
{
	std::cout << R"(
╔══════════════════════════════════════╗
║          🔰 JOB SELECTION 🔰         ║
╚══════════════════════════════════════╝

   [1] ⚔️  전사       
   [2] 🗡️  도적       
   [3] 🔮  마법사     
   [4] 🏹  궁수       
───────────────────────────────────────
   [5] 🔙 뒤로가기


)" << std::endl;
	std::cout << ">> ";

	std::cin >> CMainGame::Get_Instance().m_iInput;
}

BOOL CJobSelect::InputCheck()
{
	if (std::cin.fail() == TRUE)
	{
		std::cin.clear();
		std::cin.ignore(INT_MAX, '\n');

		return FALSE;
	}

	else if (CMainGame::Get_Instance().m_iInput <= (int)JOB_SELECT::NONE
		|| CMainGame::Get_Instance().m_iInput >= (int)JOB_SELECT::END)
	{
		return FALSE;
	}
	else if (CMainGame::Get_Instance().m_iInput == (int)JOB_SELECT::BACK)
	{
		CMainGame::Get_Instance().m_eGameLogicState = GAME_LOGIC::MAIN_MENU;
		return TRUE;
	}

	else if (CMainGame::Get_Instance().m_iInput >= (int)JOB_CREATE::WARRIOR
		&& CMainGame::Get_Instance().m_iInput <= (int)JOB_CREATE::ARCHER)
	{

		LODING_TEXT("캐릭터 생성 중")

		CMainGame::Get_Instance().m_eGameLogicState = GAME_LOGIC::JOB_CREATE;
		return TRUE;
	}
	else
	{
		return TRUE;
	}
}

void CJobSelect::Create()
{
	assert(CJobSelect::m_pInstance == nullptr);

	CJobSelect::m_pInstance = new CJobSelect();

#pragma message("////////////////////////////////// CJobSelect Level 생성 완료.////////////////////////////////////////////")
}

CJobSelect* CJobSelect::Get()
{
	assert(CJobSelect::m_pInstance != nullptr);

	return CJobSelect::m_pInstance;
}

void CJobSelect::Delete()
{
	SAFE_DELETE(CJobSelect::m_pInstance)
}