#pragma once
#include "CObj.h"

class CPlayer : public CObj 
{
private:
	friend class JobSystem;
public:
	void SetName(const std::string& _strName) override
	{
		m_Name = _strName;
	}

	std::string& GetName() override
	{
		return m_Name;
	}

	void SetHp(const INT& _Hp) override
	{
		m_Hp = _Hp;
	}

	INT& GetHp() override
	{
		return m_Hp;
	}

	INT& GetAttack() override
	{
		
		return m_Attack;
	}

	INT GetTakeDamage()
	{
		if (m_IsEquip[ATTACK_INDEX] == TRUE
			&& m_PlayerEquip[ATTACK_INDEX].m_eItemType == ITEM_TYPE::ATTACK_ITEM)
		{
			INT iResultValue =  ( m_Attack + ( m_PlayerEquip[ATTACK_INDEX].m_iAttack ) );

			return iResultValue;
		}
		else
		{
			return m_Attack;
		}
	}

	void SetAttack(const INT& _Att) override
	{
		m_Attack = _Att;
	}

	INT& GetArmor() override
	{
		return m_Armor;
	}

	INT GetTakeDefense()
	{
		if (m_IsEquip[ARMOR_INDEX] == TRUE
			&& m_PlayerEquip[ARMOR_INDEX].m_eItemType == ITEM_TYPE::ARMOR_ITEM)
		{
			INT iResultValue = (m_Armor + m_PlayerEquip[ARMOR_INDEX].m_iDefense);

			return iResultValue;
		}
		else
		{
			return m_Armor;
		}
	}

	void SetArmor(const INT& _Armor) override
	{
		m_Armor = _Armor;
	}

	void SetMaxHp(const INT& _MaxHp)
	{
		m_MaxHp = _MaxHp;
	}

	INT& GetMaxHp()
	{
		return m_MaxHp;
	}

	bool* Get_IsEquip()
	{
		return m_IsEquip;
	}

	ITEM* Get_PlayerEquip()
	{
		return m_PlayerEquip;
	}

	UINT& Get_Player_Level()
	{
		return m_uiLevel;
	}

	void Set_Player_Level(UINT _uiLevel)
	{
		m_uiLevel = _uiLevel;
	}

	UINT& Get_Player_Current_LevelExp()
	{
		return m_uiExp;
	}

	void Set_Player_Current_LevelExp(const UINT& _ExpValue)
	{
		m_uiExp = _ExpValue;
	}

	void Add_Player_Current_LevelExp(const UINT& _ExpValue)
	{
		m_uiExp += _ExpValue;
	}

	UINT& Get_Player_MaxExp()
	{
		return m_MaxExp;
	}

	void Set_Player_MaxExp(const UINT& _ExpValue)
	{
		m_MaxExp = _ExpValue;
	}

	void Add_Player_Level(const UINT& _Level)
	{
		m_uiLevel += _Level;
	}

	void Add_Player_ATTACK(const UINT& _Value)
	{
		m_Attack += _Value;
	}


protected:
	UINT m_uiLevel = 0;
	UINT m_uiExp = 0;
	UINT m_MaxExp = 0;

	ITEM m_PlayerEquip[2] = {};
	bool m_IsEquip[2] = { false, };

private:
};

