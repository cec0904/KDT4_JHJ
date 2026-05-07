#include "pch.h"
#include "CFileLoad.h"
#include "JobSystem.h"
#include "CPlayer.h"
#include "CInventory.h"

CFileLoad* CFileLoad::m_pInstance;

CFileLoad::CFileLoad()
{

}

CFileLoad::~CFileLoad()
{

}

void CFileLoad::Create()
{
	assert(CFileLoad::m_pInstance == nullptr);

	CFileLoad::m_pInstance = new CFileLoad();

#pragma message("////////////////////////////////// CFileLoad 생성 완료.////////////////////////////////////////////")
}

CFileLoad* CFileLoad::Get()
{
	return CFileLoad::m_pInstance;
}

void CFileLoad::Delete()
{
	SAFE_DELETE(CFileLoad::m_pInstance)
}

void CFileLoad::PrintDesc()
{
	std::cout << "파일이 존재하지 않습니다!" << std::endl;
}

bool CFileLoad::LoadDataAndToPlayer()
{
	GAME_DATA tLoadData = {};
	ITEM_DATA tLoadData_EquipData[2] = {};
	ITEM_DATA tLoadData_InventoryData[ARR_MAX] = {};

	CPlayer* pPlayer =  dynamic_cast<CPlayer*>(JobSystem::Get()->Get_Player());

	FILE* pFileBasic = nullptr;
	FILE* pFileEquip_Item = nullptr;
	FILE* pFileInventory_Item = nullptr;

	errno_t erErrBasic =  fopen_s(&pFileBasic, "../Data/PlayerBasicData.dat", "rb");
	errno_t erErrItem =  fopen_s(&pFileEquip_Item, "../Data/PlayerEquipData.dat", "rb");
	errno_t erErrInvnetory =  fopen_s(&pFileInventory_Item, "../Data/PlayerInventory.dat", "rb");

	if (pFileBasic != nullptr && pFileEquip_Item != nullptr)
	{
		fread(&tLoadData, sizeof(GAME_DATA), 1, pFileBasic);
		fclose(pFileBasic);

		fread(&tLoadData_EquipData, sizeof(ITEM_DATA), 2, pFileEquip_Item);
		fclose(pFileEquip_Item);

		if (pFileInventory_Item != nullptr)
		{
			fread(&tLoadData_InventoryData, sizeof(ITEM_DATA), ARR_MAX, pFileInventory_Item);
			fclose(pFileInventory_Item);
		}

		pPlayer->SetName(tLoadData.m_Data_strName);

		pPlayer->SetMaxHp(tLoadData.m_Data_MaxHp);
		pPlayer->SetHp(tLoadData.m_Data_Hp);

		pPlayer->SetAttack(tLoadData.m_Data_Attack);
		pPlayer->SetArmor(tLoadData.m_Data_Armor);

		pPlayer->Set_Player_Level(tLoadData.m_Data_uiLevel);
		pPlayer->Set_Player_MaxExp(tLoadData.m_Data_MaxExp);
		pPlayer->Set_Player_Current_LevelExp(tLoadData.m_Data_uiExp);

		{
			for (size_t x = 0; x < 2; ++x)
			{
				pPlayer->Get_IsEquip()[x] = tLoadData.m_Data_IsEquip[x];
			}
		}

		for (size_t x = 0; x < 2; ++x)
		{
			pPlayer->Get_PlayerEquip()[x].m_strName = tLoadData_EquipData[x].m_ItemStr;

			pPlayer->Get_PlayerEquip()[x].m_Desc = tLoadData_EquipData[x].m_ItemStrDesc;

			pPlayer->Get_PlayerEquip()[x].m_eItemType = tLoadData_EquipData[x].m_eItemType;

			pPlayer->Get_PlayerEquip()[x].m_iAttack = tLoadData_EquipData[x].m_iAttack;
			pPlayer->Get_PlayerEquip()[x].m_iDefense = tLoadData_EquipData[x].m_iDefense;

			pPlayer->Get_PlayerEquip()[x].m_BuyGold = tLoadData_EquipData[x].m_BuyGold;
			pPlayer->Get_PlayerEquip()[x].m_SellGold = tLoadData_EquipData[x].m_SellGold;
		}

		if (pFileInventory_Item != nullptr)
		{
			

			for (size_t x = 0; x < ARRAYSIZE(tLoadData_InventoryData); ++x)
			{
				if (tLoadData_InventoryData[x].m_eItemType != ITEM_TYPE::NONE)
				{
					CInventory::Get()->Get_InveList().push_back(new tagItem(tLoadData_InventoryData[x].m_ItemStr
						, tLoadData_InventoryData[x].m_eItemType
						, tLoadData_InventoryData[x].m_SellGold
						, tLoadData_InventoryData[x].m_BuyGold
						, tLoadData_InventoryData[x].m_ItemStrDesc
						, tLoadData_InventoryData[x].m_iAttack
						, tLoadData_InventoryData[x].m_iDefense));
				}
				else
				{
					break;
				}
			}
		}

		

		return TRUE;
	}
	else
	{
		return FALSE;
	}
}

