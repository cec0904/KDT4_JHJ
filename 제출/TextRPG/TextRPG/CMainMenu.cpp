#include "pch.h"
#include "CMainMenu.h"
#include "CConsoleMgr.h"

CMainMenu* CMainMenu::m_pInstace = NULL;

CMainMenu::CMainMenu()
{

}

CMainMenu::~CMainMenu()
{
	
}

void CMainMenu::Create()
{
	assert(CMainMenu::m_pInstace == nullptr);

	CMainMenu::m_pInstace = new CMainMenu();

#pragma message("////////////////////////////////// MainMenu Level 생성 완료.////////////////////////////////////////////")
}

CMainMenu* CMainMenu::Get()
{
	assert(CMainMenu::m_pInstace != nullptr);

	return m_pInstace;
}

void CMainMenu::Delete()
{
	assert(CMainMenu::m_pInstace != nullptr);

	SAFE_DELETE(CMainMenu::m_pInstace)
}

void CMainMenu::PrintDesc()
{
	std::cout << "1. 게임 시작" << std::endl;
	std::cout << "2. 플레이어 데이터 로드" << std::endl;
	std::cout << "3. 게임 종료" << std::endl;

	std::cout << std::endl;

	std::cout << ">>";

	std::cin >> CMainGame::Get_Instance().m_iInput;
}

BOOL CMainMenu::InputCheck()
{
	if (std::cin.fail() == TRUE)
	{
		std::cin.clear();
		std::cin.ignore(INT_MAX, '\n');

		return FALSE;
	}

	else if (CMainGame::Get_Instance().m_iInput <= ENUM_CLASS(MAIN_MENU::NONE)
		|| CMainGame::Get_Instance().m_iInput >= ENUM_CLASS(MAIN_MENU::END))
	{
		return FALSE;
	}
	else if (CMainGame::Get_Instance().m_iInput == ENUM_CLASS(MAIN_MENU::GAME_START))
	{
		CMainGame::Get_Instance().m_eGameLogicState = GAME_LOGIC::JOB_SELECT;

		return TRUE;
	}
	else if (CMainGame::Get_Instance().m_iInput == ENUM_CLASS(MAIN_MENU::GAME_PLAYER_DATA_LOAD))
	{
		CMainGame::Get_Instance().m_eGameLogicState = GAME_LOGIC::PLAYER_LOAD_DATA;

		return TRUE;
	}

	else if (CMainGame::Get_Instance().m_iInput == ENUM_CLASS(MAIN_MENU::GAME_EXIT))
	{
		// 종료 상태로 감
		CMainGame::Get_Instance().m_eGameLogicState = GAME_LOGIC::PROGRAM_EXIT;

		return TRUE;
	}
	else
	{
		return TRUE;
	}
	
}

void CMainMenu::Ready_Print_Title()
{
	std::cout << R"(
██████╗ ██████╗  ██████╗      ██████╗  ██████╗  ██████╗ 
██╔══██╗██╔═══██╗██╔═══██╗    ██╔══██╗██╔═══██╗██╔════╝ 
██████╔╝██║   ██║██║   ██║    ██████╔╝██║   ██║██║  ███╗
██╔═══╝ ██║   ██║██║   ██║    ██╔═══╝ ██║   ██║██║   ██║
██║     ╚██████╔╝╚██████╔╝    ██║     ╚██████╔╝╚██████╔╝
╚═╝      ╚═════╝  ╚═════╝     ╚═╝      ╚═════╝  ╚═════╝ 

      ▄████▄   ▄▄▄       ▄████▄   ██ ▄█▀ ▒█████   ███▄ ▄███▓
     ▒██▀ ▀█  ▒████▄    ▒██▀ ▀█   ██▄█▒ ▒██▒  ██▒▓██▒▀█▀ ██▒
     ▒▓█    ▄ ▒██  ▀█▄  ▒▓█    ▄ ▓███▄░ ▒██░  ██▒▓██    ▓██░
     ▒▓▓▄ ▄██▒░██▄▄▄▄██ ▒▓▓▄ ▄██▒▓██ █▄ ▒██   ██░▒██    ▒██ 
     ▒ ▓███▀ ░ ▓█   ▓██▒▒ ▓███▀ ░▒██▒ █▄░ ████▓▒░▒██▒   ░██▒
     ░ ░▒ ▒  ░ ▒▒   ▓▒█░░ ░▒ ▒  ░▒ ▒▒ ▓▒░ ▒░▒░▒░ ░ ▒░   ░  ░
       ░  ▒     ▒   ▒▒ ░  ░  ▒   ░ ░▒ ▒░  ░ ▒ ▒░ ░  ░      ░
     ░          ░   ▒   ░        ░ ░░ ░ ░ ░ ░ ▒  ░      ░   
     ░ ░            ░  ░░ ░      ░  ░       ░ ░         ░   
     ░                    ░                                 

        ⚔️  PRESS START TO BEGIN YOUR GAME ⚔️
)" << std::endl;
}

