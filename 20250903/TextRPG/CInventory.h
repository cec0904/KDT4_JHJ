#pragma once
#include "CMainGame.h"
#include "CLevel.h"

class CInventory : public CLevel
{
public:
	static void Create();
	static CInventory* Get();
	static void Delete();

public:
	// CLevel을(를) 통해 상속됨
	BOOL& GetGameLoop() override
	{
		return m_bIsGameLoop;
	}

	void SetGameLoop(const BOOL& _Loop) override
	{
		m_bIsGameLoop = _Loop;
	}

	std::vector<tagItem*>& Get_InveList()
	{
		return m_Inven;
	}

	UINT& GetMoney()
	{
		return m_Money;
	}

	void SetMoney(const UINT& _Money)
	{
		m_Money = _Money;
	}

	UINT& Get_TempIndex()
	{
		return m_iTempIndex;
	}

	void Set_TempIndex(UINT _uiTempValue)
	{
		m_iTempIndex = _uiTempValue;
	}

	void Add_Player_Inventory_Gold(const UINT& _GoldValue)
	{
		m_Money += _GoldValue;
	}

public:
	void Setting();
	void PrintDesc() override;
	BOOL InputCheck() override;
	size_t SelectGear();
	void EquipGear();
	void SellGear();


protected:

private:
	CInventory();
	virtual ~CInventory();

private:
	static CInventory* m_pInstance;

	std::vector<tagItem*> m_Inven = {};

	int m_szIndex = 0;

	UINT m_Money = 5000;

	UINT m_iTempIndex = 0;
};

