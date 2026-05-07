#include "pch.h"
#include "CShop.h"
#include "CConsoleMgr.h"
#include "CInventory.h"

CShop* CShop::m_pInstance = nullptr;

CShop::CShop()
{

}

CShop::~CShop()
{
	for (auto& ptr : m_vecShopList)
	{
		SAFE_DELETE(ptr);
	}
}

void CShop::Setting()
{
	CShop::Get()->Add_Item("영호쌤의 도란검", ITEM_TYPE::ATTACK_ITEM, 100, 150, "영호썜의 도란검이다.", 3, 0);
	CShop::Get()->Add_Item("형준이의 방패", ITEM_TYPE::ARMOR_ITEM, 100, 200, "형준이의 방패이다.", 0, 2);
	CShop::Get()->Add_Item("길호형의 핸드폰", ITEM_TYPE::ARMOR_ITEM, 100, 300, "길호형의 핸드폰이다.", 0, 1);	
	CShop::Get()->Add_Item("경식형의 필통", ITEM_TYPE::ATTACK_ITEM, 100, 300, "경식형의 아끼는 필통이다.",2, 0);	

#pragma message("////////////////////////////////// 상점 아이템 생성 완료.////////////////////////////////////////////")
}

void CShop::Add_Item(const std::string& _strItemName
	, const ITEM_TYPE& _eItemType
	, const INT& _SellGold
	, const INT& _BuyGold
	, const std::string& _Desc
	, const INT& _iAttack
	, const INT& _iDefense)
{
	m_vecShopList.push_back(new tagItem(_strItemName, _eItemType, _SellGold, _BuyGold, _Desc, _iAttack, _iDefense));
}

void CShop::PrintDesc()
{
	m_szIndex = 0;

	std::cout << "\n======================[ 🛒 상점 목록 ]======================\n\n";

	for (size_t x = 0; x < m_vecShopList.size(); ++x)
	{
		auto& item = m_vecShopList[x];
		std::string itemType = (item->m_eItemType == ITEM_TYPE::ATTACK_ITEM ? "⚔️ 무기" : "🛡️ 방어구");
		std::string stat = (item->m_iAttack != 0 ? "공격력 : " + std::to_string(item->m_iAttack) : "방어력 : " + std::to_string(item->m_iDefense));

		std::cout << "------------------------------------------------------------\n";
		std::cout << "[" << (x + 1) << "] " << item->m_strName << "\n";
		std::cout << "💰 가격 : " << item->m_BuyGold << "골드\n";
		std::cout << "📜 설명 : " << item->m_Desc << "\n";
		std::cout << "🔧 타입 : " << itemType << "\n";
		std::cout << "📊 스탯 : " << stat << "\n";
		std::cout << "------------------------------------------------------------\n\n";

		++m_szIndex;
	}

	std::cout << "[" << (m_szIndex + 1) << "] ❌ 나가기\n\n";
	std::cout << "💵 현재 소지금 : " << CInventory::Get()->GetMoney() << "골드\n";
	std::cout << "============================================================\n";
	std::cout << "원하는 항목 번호를 입력하세요 >> ";

	std::cin >> CMainGame::Get_Instance().m_iInput;
	std::cout << std::endl;
}

BOOL CShop::InputCheck()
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
		CShop::Get()->Purchase();
		CMainGame::Get_Instance().m_eGameLogicState = GAME_LOGIC::SHOP;

		return TRUE;
	}
}

void CShop::Purchase()
{
	auto& invenList = CInventory::Get()->Get()->Get_InveList();
	auto& shopItem = m_vecShopList[CMainGame::Get_Instance().m_iInput - 1];


	if (CInventory::Get()->GetMoney() < (UINT)shopItem->m_BuyGold)
	{
		std::cout << "돈이 부족합니다!" << std::endl;

		if (CInventory::Get()->GetMoney() <= 0)
		{
			CInventory::Get()->SetMoney(0);
		}
	}
	else
	{
		if (std::find(invenList.begin(), invenList.end(), shopItem) != invenList.end())
		{
			// 이미 인벤토리에 있음
			std::cout << "중복구매 불가능!" << std::endl;
			CConsoleMgr::Get()->Ready_Pause();

			if (CInventory::Get()->GetMoney() <= 0)
			{
				CInventory::Get()->SetMoney(0);
			}

			return;
		}
		else
		{
			CInventory::Get()->Get()->Get_InveList().push_back(m_vecShopList[CMainGame::Get_Instance().m_iInput - 1]);
			CInventory::Get()->GetMoney() -= shopItem->m_BuyGold;

			if (CInventory::Get()->GetMoney() <= 0)
			{
				CInventory::Get()->SetMoney(0);
			}

			std::cout << shopItem->m_strName << " 구매를 완료했습니다!" << std::endl;
		}
	}
	CConsoleMgr::Get()->Ready_Pause();
}

void CShop::Create()
{
	assert(CShop::m_pInstance == nullptr);

	CShop::m_pInstance = new CShop();

#pragma message("////////////////////////////////// CShop Level 생성 완료.////////////////////////////////////////////")

}

CShop* CShop::Get()
{
	assert(CShop::m_pInstance != nullptr);

	return CShop::m_pInstance;
}

void CShop::Delete()
{
	SAFE_DELETE(CShop::m_pInstance);
}
