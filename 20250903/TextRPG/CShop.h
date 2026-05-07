#pragma once
#include "CMainGame.h"
#include "CLevel.h"

class CShop : public CLevel
{
public:
	static void	Create();
	static CShop*	Get();
	static void	Delete();

public:
	void Setting();
	void Add_Item(const std::string& _strItemName
		, const ITEM_TYPE& _eItemType
		, const INT& _SellGold
		, const INT& _BuyGold
		, const std::string& _Desc
		, const INT& _iAttack
		, const INT& _iDefense);

	void PrintDesc() override;

	std::vector<tagItem*>& Get_ShopList()
	{
		return m_vecShopList;
	}

public:
	BOOL& GetGameLoop() override
	{
		return m_bIsGameLoop;
	}

	void SetGameLoop(const BOOL& _Loop) override
	{
		m_bIsGameLoop = _Loop;
	}

	BOOL InputCheck() override;
	void Purchase();

protected:
	void Free();

private:
	CShop();
	virtual ~CShop();

private:
	static CShop* m_pInstance;

	std::vector<tagItem*> m_vecShopList = {};
	BOOL m_bIsGameLoop = FALSE;

	size_t m_szIndex = 0;
};

