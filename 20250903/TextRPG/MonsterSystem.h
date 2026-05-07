#pragma once
#include "CObj.h"


class MonsterSystem
{
public:
	static void Create();
	static MonsterSystem* Get();
	static void Delete();

public:
	HRESULT MonsterCreate(const size_t& _MonsterType);
	void Show_Info();

	INT GenerateMonsterExp(const INT& _uiMinExp, const INT& _uiMaxExp)
	{
		return (rand() % (_uiMaxExp - _uiMinExp + 1) + _uiMinExp);
	}

	INT GenaeateMonsterGold(const INT& _uiMinGold, const INT& _uiMaxGold)
	{
		return (rand() % (_uiMaxGold - _uiMinGold + 1) + _uiMinGold);
	}

public:
	void Ready_GoblinPrint();
	void Ready_IceGolemPrint();
	void Ready_UndeadPrint();
	void Ready_DrangonPrint();

	CObj* Get_Monster()
	{
		return m_Monster;
	}
protected:

private:
	MonsterSystem();
	virtual ~MonsterSystem();
private:
	static MonsterSystem* m_pInstance;
	class CObj* m_Monster = nullptr;
};

