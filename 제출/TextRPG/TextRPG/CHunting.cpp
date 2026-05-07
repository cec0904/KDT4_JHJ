#include "pch.h"
#include "CHunting.h"

CHunting* CHunting::m_pInstance = nullptr;

CHunting::CHunting()
{

}

CHunting::~CHunting()
{

}

void CHunting::Create()
{
	assert(CHunting::m_pInstance == nullptr);

	CHunting::m_pInstance = new CHunting();

#pragma message("////////////////////////////////// CHunting Level 생성 완료.////////////////////////////////////////////")
}

CHunting* CHunting::Get()
{
	assert(CHunting::m_pInstance != nullptr);

	return CHunting::m_pInstance;
}

void CHunting::Delete()
{
	SAFE_DELETE(CHunting::m_pInstance);
}

void CHunting::PrintDesc()
{
	std::cout << "1. 싸우기" << std::endl;
	std::cout << "2. 도망치기" << std::endl;
	std::cout << ">>";

	std::cin >> CMainGame::Get_Instance().m_iInput;
}

BOOL CHunting::InputCheck()
{
	if (std::cin.fail() == TRUE)
	{
		std::cin.clear();
		std::cin.ignore(INT_MAX, '\n');

		return FALSE;
	}

	else if (CMainGame::Get_Instance().m_iInput <= ENUM_CLASS(FIGHT::NONE)
		|| CMainGame::Get_Instance().m_iInput >= ENUM_CLASS(FIGHT::END))
	{
		return FALSE;
	}

	else if (CMainGame::Get_Instance().m_iInput == ENUM_CLASS(FIGHT::GO_RUN))
	{
		CMainGame::Get_Instance().m_eGameLogicState = GAME_LOGIC::VILLAGE;

		return TRUE;
	}
	else if (CMainGame::Get_Instance().m_iInput == ENUM_CLASS(FIGHT::GO_FIGHT))
	{
		return TRUE;
	}
	else
	{
		return TRUE;
	}
}