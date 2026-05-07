#include "pch.h"
#include "CVillage.h"

CVillage* CVillage::m_pInstance = nullptr;

CVillage::CVillage()
{

}

CVillage::~CVillage()
{

}

void CVillage::Create()
{
	assert(CVillage::m_pInstance == nullptr);
	CVillage::m_pInstance = new CVillage();

#pragma message("////////////////////////////////// CVillage Level 생성 완료.////////////////////////////////////////////")
}

CVillage* CVillage::Get()
{
	assert(CVillage::m_pInstance != nullptr);

	return CVillage::m_pInstance;
}

void CVillage::Delete()
{
	SAFE_DELETE(CVillage::m_pInstance);
}

void CVillage::PrintDesc()
{
	std::cout << "1. 사냥터" << std::endl;
	std::cout << "2. 상점" << std::endl;
	std::cout << "3. 인벤토리" << std::endl;
	std::cout << "4. 교회(치료소)" << std::endl;
	std::cout << "5. 데이터 저장" << std::endl;
	std::cout << std::endl;

	std::cout << ">>";

	std::cin >> CMainGame::Get_Instance().m_iInput;
}

BOOL CVillage::InputCheck()
{
	if (std::cin.fail() == TRUE)
	{
		std::cin.clear();
		std::cin.ignore(INT_MAX, '\n');

		return FALSE;
	}

	else if (CMainGame::Get_Instance().m_iInput <= ENUM_CLASS(VILLAGE::NONE)
		|| CMainGame::Get_Instance().m_iInput >= ENUM_CLASS(VILLAGE::END))
	{
		return FALSE;
	}

	else if (CMainGame::Get_Instance().m_iInput == ENUM_CLASS(VILLAGE::GO_HUTTING))
	{
		CMainGame::Get_Instance().m_eGameLogicState = GAME_LOGIC::MONSTER_SELECT;

		return TRUE;
	}

	else if (CMainGame::Get_Instance().m_iInput == ENUM_CLASS(VILLAGE::GO_SHOP))
	{
		CMainGame::Get_Instance().m_eGameLogicState = GAME_LOGIC::SHOP;

		return TRUE;
	}
	else if (CMainGame::Get_Instance().m_iInput == ENUM_CLASS(VILLAGE::GO_INVENTORY))
	{
		CMainGame::Get_Instance().m_eGameLogicState = GAME_LOGIC::INVENTORY;

		return TRUE;
	}
	else if (CMainGame::Get_Instance().m_iInput == ENUM_CLASS(VILLAGE::GO_CHURCH))
	{
		CMainGame::Get_Instance().m_eGameLogicState = GAME_LOGIC::CHURCH;

		return TRUE;
	}
	else if (CMainGame::Get_Instance().m_iInput == ENUM_CLASS(VILLAGE::GO_SAVE_DATA))
	{
		CMainGame::Get_Instance().m_eGameLogicState = GAME_LOGIC::PLAYER_SAVE_DATA;

		return TRUE;
	}
	else
	{
		return TRUE;
	}
}


