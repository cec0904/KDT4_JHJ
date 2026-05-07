#include "pch.h"
#include "CInventory.h"
#include "JobSystem.h"
#include "CPlayer.h"
#include "CConsoleMgr.h"

CInventory* CInventory::m_pInstance = nullptr;

CInventory::CInventory()
{

}

CInventory::~CInventory()
{

}

void CInventory::Create()
{
	assert(CInventory::m_pInstance == nullptr);

	CInventory::m_pInstance = new CInventory();

#pragma message("////////////////////////////////// CInventory Level 생성 완료.////////////////////////////////////////////")
}

CInventory* CInventory::Get()
{
	assert(CInventory::m_pInstance != nullptr);


	return CInventory::m_pInstance;
}

void CInventory::Delete()
{
	SAFE_DELETE(CInventory::m_pInstance);
}

void CInventory::Setting()
{

}

void CInventory::PrintDesc()
{
	CPlayer* pTempPlayer = dynamic_cast<CPlayer*>(JobSystem::Get()->Get_Player());
	std::cout << "=========================[INFO]=========================" << std::endl;
	std::cout << "무기 : " << (pTempPlayer->Get_PlayerEquip()[ATTACK_INDEX].m_strName == "" ? "미장착" : pTempPlayer->Get_PlayerEquip()[ATTACK_INDEX].m_strName) << std::endl;
	std::cout << "무기 장착 상태 : " << (pTempPlayer->Get_IsEquip()[ATTACK_INDEX] == TRUE ? "TRUE" : "FALSE") << std::endl;

	std::cout << std::endl;

	std::cout << "방어구 : " << (pTempPlayer->Get_PlayerEquip()[ARMOR_INDEX].m_strName == "" ? "미장착" : pTempPlayer->Get_PlayerEquip()[ARMOR_INDEX].m_strName) << std::endl;
	std::cout << "방어 장착 상태 : " << (pTempPlayer->Get_IsEquip()[ARMOR_INDEX] == TRUE ? "TRUE" : "FALSE") << std::endl;

	std::cout << std::endl;

	m_szIndex = 0;

	std::cout << "=========================[INVENTORY]=========================" << std::endl;

	for (size_t x = 0; x < m_Inven.size(); ++x)
	{
		std::cout << "[" << (x + 1) << "]" << "\t" << "이름 : " << m_Inven[x]->m_strName << "\t" << "판매 가격 : " << m_Inven[x]->m_SellGold
			<< "\t" << "설명 : " << m_Inven[x]->m_Desc << "장비 타입 : " << (m_Inven[x]->m_eItemType == ITEM_TYPE::ATTACK_ITEM ? "무기" : "방어구");
		std::cout << std::endl;
		std::cout << std::endl;

		++m_szIndex;
	}
	std::cout << "=========================[INVENTORY]=========================" << std::endl;
	std::cout << std::endl;

	std::cout << "[" << (m_szIndex + 1) << "]" << "나가기" << std::endl;
	std::cout << std::endl;
	std::cout << ">>";

	std::cin >> CMainGame::Get_Instance().m_iInput;
}

BOOL CInventory::InputCheck()
{
	if (std::cin.fail() == TRUE)
	{
		std::cin.clear();
		std::cin.ignore(INT_MAX, '\n');

		return FALSE;
	}
	else if (CMainGame::Get_Instance().m_iInput == (m_szIndex + 1))
	{
		CMainGame::Get_Instance().m_eGameLogicState = GAME_LOGIC::VILLAGE;

		return TRUE;
	}
	else if (CMainGame::Get_Instance().m_iInput <= 0 || CMainGame::Get_Instance().m_iInput > (m_szIndex + 1))
	{
		return FALSE;
	}
	else
	{
		CInventory::Get()->Set_TempIndex(CMainGame::Get_Instance().m_iInput);

		CInventory::SelectGear();

		if (CMainGame::Get_Instance().m_iInput == ENUM_CLASS(SHOP_SELECT::EQUIP))
		{
			CInventory::EquipGear();
		}
		else if (CMainGame::Get_Instance().m_iInput == ENUM_CLASS(SHOP_SELECT::SELL))
		{
			CInventory::SellGear();
		}
		else if (CMainGame::Get_Instance().m_iInput == ENUM_CLASS(SHOP_SELECT::PREV))
		{
			return FALSE;
		}
		else
		{
			std::cout << "잘못된 입력입니다." << std::endl;
			CConsoleMgr::Get()->Ready_Pause();
			return FALSE;
		}
		return TRUE;
	}
}

size_t CInventory::SelectGear()
{
	std::cout << "1. 장착하기" << "\t" << "2. 판매하기" "\t" << "3. 전 단계" << std::endl;
	std::cout << ">>";

	std::cin >> CMainGame::Get_Instance().m_iInput;

	// 1. 장착이라면,
	if (CMainGame::Get_Instance().m_iInput == ENUM_CLASS(SHOP_SELECT::EQUIP))
	{
		return ENUM_CLASS(SHOP_SELECT::EQUIP);
	}
	// 2. 판매 하기라면,
	if (CMainGame::Get_Instance().m_iInput == ENUM_CLASS(SHOP_SELECT::SELL))
	{
		return ENUM_CLASS(SHOP_SELECT::SELL);
	}
	// 3. 전 단계라면,
	if (CMainGame::Get_Instance().m_iInput == ENUM_CLASS(SHOP_SELECT::PREV))
	{
		return ENUM_CLASS(SHOP_SELECT::PREV);
	}
	// 그 외라면,
	else
	{
		return ENUM_CLASS(SHOP_SELECT::LOOP);
	}
}

void CInventory::EquipGear()
{
	const UINT TEMP_INDEX = (CInventory::Get()->Get_TempIndex() - 1);

	auto& invenList = CInventory::Get()->Get_InveList()[TEMP_INDEX];
	CPlayer* pTempPlayer = dynamic_cast<CPlayer*>(JobSystem::Get()->Get_Player());

	{
		// 1. 무기장비 장착
		if ((invenList->m_eItemType == ITEM_TYPE::ATTACK_ITEM) == TRUE)
		{
			if (pTempPlayer != nullptr)
			{
				if (pTempPlayer->Get_IsEquip()[ATTACK_INDEX] == TRUE &&
					pTempPlayer->Get_PlayerEquip()[ATTACK_INDEX].m_strName == CInventory::Get()->Get_InveList()[TEMP_INDEX]->m_strName)
				{
					std::cout << "중복된 무기는 장착할 수 없습니다." << std::endl;

					CInventory::Get()->Set_TempIndex(0);

					CConsoleMgr::Get()->Ready_Pause();

					return;
				}
				else if (pTempPlayer->Get_IsEquip()[ATTACK_INDEX] == TRUE &&
					pTempPlayer->Get_PlayerEquip()[ATTACK_INDEX].m_strName != CInventory::Get()->Get_InveList()[TEMP_INDEX]->m_strName)
				{
					auto temp = pTempPlayer->Get_PlayerEquip()[ATTACK_INDEX];

					pTempPlayer->Get_PlayerEquip()[ATTACK_INDEX] = (*CInventory::Get()->Get_InveList()[TEMP_INDEX]);

					(*CInventory::Get()->Get_InveList()[TEMP_INDEX]) = temp;

					std::cout << "무기를 교체 했습니다!" << std::endl;

					CInventory::Get()->Set_TempIndex(0);

				}
				else
				{
					pTempPlayer->Get_IsEquip()[ATTACK_INDEX] = TRUE;
					pTempPlayer->Get_PlayerEquip()[ATTACK_INDEX] = *invenList;
					CConsoleMgr::Get()->Ready_Pause();

					std::cout << "무기 : " << pTempPlayer->Get_PlayerEquip()[ATTACK_INDEX].m_strName << " 를 장착했습니다!" << std::endl;

					// 해당 인덱스를 삭제
					CInventory::Get()->Get_InveList().erase(CInventory::Get()->Get_InveList().begin() + TEMP_INDEX);

					CInventory::Get()->Set_TempIndex(0);
				}
			}
			else
			{
				MSG_ERR_BOX("Player 다운 캐스팅 실패");
			}
		}
		// 2. 무기장비 장착
		else if ((invenList->m_eItemType == ITEM_TYPE::ARMOR_ITEM) == TRUE)
		{
			if (pTempPlayer != nullptr)
			{
				if (pTempPlayer->Get_IsEquip()[ARMOR_INDEX] == TRUE &&
					pTempPlayer->Get_PlayerEquip()[ARMOR_INDEX].m_strName == CInventory::Get()->Get_InveList()[TEMP_INDEX]->m_strName)
				{
					std::cout << "중복된 방어구는 장착할 수 없습니다." << std::endl;

					CInventory::Get()->Set_TempIndex(0);

					CConsoleMgr::Get()->Ready_Pause();

					return;
				}
				else if (pTempPlayer->Get_IsEquip()[ARMOR_INDEX] == TRUE &&
					pTempPlayer->Get_PlayerEquip()[ARMOR_INDEX].m_strName != CInventory::Get()->Get_InveList()[TEMP_INDEX]->m_strName)
				{
					auto temp = pTempPlayer->Get_PlayerEquip()[ARMOR_INDEX];

					pTempPlayer->Get_PlayerEquip()[ARMOR_INDEX] = (*CInventory::Get()->Get_InveList()[TEMP_INDEX]);

					(*CInventory::Get()->Get_InveList()[TEMP_INDEX]) = temp;

					std::cout << "방어구를 교체 했습니다!" << std::endl;

					CInventory::Get()->Set_TempIndex(0);
				}
				else
				{
					pTempPlayer->Get_IsEquip()[ARMOR_INDEX] = TRUE;
					pTempPlayer->Get_PlayerEquip()[ARMOR_INDEX] = *invenList;
					CConsoleMgr::Get()->Ready_Pause();

					std::cout << "방어구 : " << pTempPlayer->Get_PlayerEquip()[ARMOR_INDEX].m_strName << " 를 장착했습니다!" << std::endl;

					// 해당 인덱스를 삭제
					CInventory::Get()->Get_InveList().erase(CInventory::Get()->Get_InveList().begin() + TEMP_INDEX);

					CInventory::Get()->Set_TempIndex(0);
				}
			}
			else
			{
				MSG_ERR_BOX("Player 다운 캐스팅 실패");
			}
		}
	}
}

void CInventory::SellGear()
{
	// 여기 오류 수정 (그 전에 눌렀던 값 Temp로 받아주고 그걸 인덱스로 해야겠음)
	const UINT TEMP_INDEX = (CInventory::Get()->Get_TempIndex() - 1);

	auto& invenList = CInventory::Get()->Get_InveList()[TEMP_INDEX];
	CPlayer* pTempPlayer = dynamic_cast<CPlayer*>(JobSystem::Get()->Get_Player());

	CInventory::Get()->GetMoney() += invenList->m_BuyGold;

	std::cout << invenList->m_strName << " 를" << "팔았습니다." << "판매가격 : " << invenList->m_SellGold << std::endl;

	// 리스트 비워준다.
	CInventory::Get()->Get_InveList().erase(CInventory::Get()->Get_InveList().begin() + m_iTempIndex - 1);

	// 혹시 모르니까 다시 0으로
	CInventory::Get()->Set_TempIndex(0);

	CConsoleMgr::Get()->Ready_Pause();
}