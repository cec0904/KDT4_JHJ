#include "pch.h"
#include "CMonsterSelect.h"
#include "CConsoleMgr.h"

CMonsterSelect* CMonsterSelect::m_pInstance = nullptr;


CMonsterSelect::CMonsterSelect()
{

}

CMonsterSelect::~CMonsterSelect()
{

}

void CMonsterSelect::Create()
{
	assert(CMonsterSelect::m_pInstance == nullptr);

	CMonsterSelect::m_pInstance = new CMonsterSelect();

#pragma message("////////////////////////////////// CMonsterSelect Level 생성 완료.////////////////////////////////////////////")
}

CMonsterSelect* CMonsterSelect::Get()
{
	assert(CMonsterSelect::m_pInstance != nullptr);

	return CMonsterSelect::m_pInstance;
}

void CMonsterSelect::Delete()
{
	SAFE_DELETE(CMonsterSelect::m_pInstance);
}

void CMonsterSelect::PrintDesc()
{
	std::cout << "\n========== 🐾 몬스터 선택 ==========\n";
	std::cout << "  [1] 👺 고블린\n";
	std::cout << "  [2] ❄️ 아이스 골렘\n";
	std::cout << "  [3] ⚔️ 언데드 나이트\n";
	std::cout << "  [4] 🐉 드래곤\n";
	std::cout << "\n  [5] 🔙 전 단계\n";
	std::cout << "====================================\n";
	std::cout << ">> ";

	std::cin >> CMainGame::Get_Instance().m_iInput;
	std::cout << std::endl;
}

BOOL CMonsterSelect::InputCheck()
{
	if (std::cin.fail() == TRUE)
	{
		std::cin.clear();
		std::cin.ignore(INT_MAX, '\n');

		return FALSE;
	}

	else if (CMainGame::Get_Instance().m_iInput <= ENUM_CLASS(MONSTER_TYPE::NONE)
		|| CMainGame::Get_Instance().m_iInput >= ENUM_CLASS(MONSTER_TYPE::END))
	{
		return FALSE;
	}

	else if (CMainGame::Get_Instance().m_iInput == ENUM_CLASS(MONSTER_TYPE::BACK))
	{
		CMainGame::Get_Instance().m_eGameLogicState = GAME_LOGIC::VILLAGE;

		return TRUE;
	}

	else if (CMainGame::Get_Instance().m_iInput >= ENUM_CLASS(MONSTER_TYPE::GOBLIN)
		|| CMainGame::Get_Instance().m_iInput <= ENUM_CLASS(MONSTER_TYPE::DRAGON))
	{
		CMainGame::Get_Instance().m_eGameLogicState = GAME_LOGIC::MONSTER_CREATE;

		LODING_TEXT("몬스터 잡으러 가는 중");

		return TRUE;
	}
	else
	{
		return TRUE;
	}
}