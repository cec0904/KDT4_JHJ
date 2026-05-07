#pragma once
#include "CObj.h"

class CMonster : public CObj
{

public:
	CMonster();
	virtual ~CMonster();

private:
	friend class MonsterSystem;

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

	void SetAttack(const INT& _Att) override
	{
		m_Attack = _Att;
	}

	INT& GetArmor() override
	{
		return m_Armor;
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

	MONSTER_TYPE& Get_MonsterType()
	{
		return m_eMonsterType;
	}

	void Set_MonsterType(const MONSTER_TYPE& _Type)
	{
		m_eMonsterType = _Type;
	}

	void Set_Monster_Exp(const UINT& _uiMin, const UINT& _uiMax)
	{
		m_uiMinExp = _uiMax;
		m_uiMinExp = _uiMin;
	}

	UINT& GetMinExp()
	{
		return m_uiMinExp;
	}

	UINT& GetMaxExp()
	{
		return m_uiMaxExp;
	}

	void Set_Monster_Gold(const UINT& _uiMinGold, const UINT& _uiMaxGold)
	{
		m_uiMinGold = _uiMinGold;
		m_uiMaxGold = _uiMaxGold;
	}

	UINT& GetMinGold()
	{
		return m_uiMinGold;
	}

	UINT& GetMaxGold()
	{
		return m_uiMaxGold;
	}

protected:

private:
	UINT	m_uiMinExp = 0;
	UINT	m_uiMaxExp = 0;
	UINT	m_uiMinGold = 0;
	UINT	m_uiMaxGold = 0;

	MONSTER_TYPE m_eMonsterType = MONSTER_TYPE::NONE;

};

