#include "pch.h"
#include "CFileSave.h"
#include "JobSystem.h"
#include "CPlayer.h"
#include "CInventory.h"

CFileSave* CFileSave::m_pInstance = nullptr;

CFileSave::CFileSave()
{

}

CFileSave::~CFileSave()
{

}

void CFileSave::Create()
{
	assert(CFileSave::m_pInstance == nullptr);

	CFileSave::m_pInstance = new CFileSave();

#pragma message("////////////////////////////////// CFileSave 생성 완료.////////////////////////////////////////////")
}

CFileSave* CFileSave::Get()
{
	assert(CFileSave::m_pInstance != nullptr);

	return CFileSave::m_pInstance;
}

void CFileSave::Delete()
{
	SAFE_DELETE(CFileSave::m_pInstance);
}

void CFileSave::Ready_PlayerDataToStruct()
{
	CPlayer* pPlayer = dynamic_cast<CPlayer*> (JobSystem::Get()->Get_Player());

	CHECK_DOWNCAST(pPlayer, "pPlayer")


	// tGAME_DATA(기본 능력치 및 머니~)
	GAME_DATA tGAME_DATA = {};

	// 데이터 구조체에 담아놓기
	{
		strcpy_s(tGAME_DATA.m_Data_strName, pPlayer->GetName().c_str());

		tGAME_DATA.m_Data_Attack = pPlayer->GetAttack();
		tGAME_DATA.m_Data_Armor = pPlayer->GetArmor();
		
		tGAME_DATA.m_Data_Hp = pPlayer->GetHp();
		tGAME_DATA.m_Data_MaxHp = pPlayer->GetMaxHp();
		
		tGAME_DATA.m_Data_Money = CInventory::Get()->GetMoney();

		tGAME_DATA.m_Data_MaxExp = pPlayer->Get_Player_MaxExp();
		tGAME_DATA.m_Data_uiExp = pPlayer->Get_Player_Current_LevelExp();
		tGAME_DATA.m_Data_uiLevel = pPlayer->Get_Player_Level();

		// 장착 했는지 안 했는지 확인 하는 변수도 저장 싸악~
		 {
		 	for (size_t x = 0; x < 2; ++x)
		 	{
		 		tGAME_DATA.m_Data_IsEquip[x] = (pPlayer->Get_IsEquip()[x]);
		 	}
		 }		
	}

	// tGame_Equip_DATA(장착하고 있던 아이템)
	ITEM_DATA tGame_Equip_DATA[2] = {};

	{
		for (size_t x = 0; x < 2; ++x)
		{
			// 이름
			strcpy_s(tGame_Equip_DATA[x].m_ItemStr, pPlayer->Get_PlayerEquip()[x].m_strName.c_str());
			strcpy_s(tGame_Equip_DATA[x].m_ItemStrDesc, pPlayer->Get_PlayerEquip()[x].m_Desc.c_str());

			tGame_Equip_DATA[x].m_eItemType = pPlayer->Get_PlayerEquip()[x].m_eItemType;
			tGame_Equip_DATA[x].m_iAttack = pPlayer->Get_PlayerEquip()[x].m_iAttack;
			tGame_Equip_DATA[x].m_iDefense = pPlayer->Get_PlayerEquip()[x].m_iDefense;
			tGame_Equip_DATA[x].m_BuyGold = pPlayer->Get_PlayerEquip()[x].m_BuyGold;
			tGame_Equip_DATA[x].m_SellGold = pPlayer->Get_PlayerEquip()[x].m_SellGold;
		}	
	}

	const size_t SAVE_INVEN_SIZE = (CInventory::Get()->Get_InveList().size() != 0 ? CInventory::Get()->Get_InveList().size() : NO_INVEN);

	// tGame_Inventory_DATA(인벤토리 아이템들)
	ITEM_DATA tGame_Inventory_DATA[ARR_MAX] = {};

	if (SAVE_INVEN_SIZE != NO_INVEN)
	{
		for (size_t x = 0; x < SAVE_INVEN_SIZE; ++x)
		{
			strcpy_s(tGame_Inventory_DATA[x].m_ItemStr, (CInventory::Get()->Get_InveList()[x]->m_strName.c_str()));
			strcpy_s(tGame_Inventory_DATA[x].m_ItemStrDesc, (CInventory::Get()->Get_InveList()[x]->m_Desc.c_str()));

			tGame_Inventory_DATA[x].m_eItemType = CInventory::Get()->Get_InveList()[x]->m_eItemType;
			tGame_Inventory_DATA[x].m_iAttack = CInventory::Get()->Get_InveList()[x]->m_iAttack;
			tGame_Inventory_DATA[x].m_iDefense = CInventory::Get()->Get_InveList()[x]->m_iDefense;
			tGame_Inventory_DATA[x].m_BuyGold = CInventory::Get()->Get_InveList()[x]->m_BuyGold;
			tGame_Inventory_DATA[x].m_SellGold = CInventory::Get()->Get_InveList()[x]->m_SellGold;
		}
	}

	FILE* pFileBasic = nullptr;
	FILE* pFileEquipItem = nullptr;

	FILE* pFileInventory = nullptr;

	errno_t erErrBasic;
	errno_t erErrItem ;
	errno_t erErrInvnetory;

	erErrBasic = fopen_s(&pFileBasic, "../Data/PlayerBasicData.dat", "wb");
	erErrItem = fopen_s(&pFileEquipItem, "../Data/PlayerEquipData.dat", "wb");
	erErrInvnetory = fopen_s(&pFileInventory, "../Data/PlayerInventory.dat", "wb");

	// 파일 쓰기 성공
	if (pFileBasic != nullptr && pFileEquipItem != nullptr)
	{
		fwrite(&tGAME_DATA, sizeof(GAME_DATA), 1, pFileBasic);
		fclose(pFileBasic);

		fwrite(&tGame_Equip_DATA, sizeof(ITEM_DATA), 2, pFileEquipItem);
		fclose(pFileEquipItem);

		if (SAVE_INVEN_SIZE != NO_INVEN && pFileInventory != nullptr)
		{
			fwrite(&tGame_Inventory_DATA, sizeof(ITEM_DATA), SAVE_INVEN_SIZE, pFileInventory);
			fclose(pFileInventory);
		}
	}
	else
	{
		MSG_ERR_BOX("파일 저장에 실패했습니다.");
	}
}

void CFileSave::PrintDesc()
{
	std::cout << "플레이어 데이터를 저장했습니다." << std::endl;
}
