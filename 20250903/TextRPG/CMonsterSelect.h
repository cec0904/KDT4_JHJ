#pragma once
#include "CMainGame.h"
#include "CLevel.h"

class CMonsterSelect : public CLevel
{
public:
	static void Create();
	static CMonsterSelect* Get();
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

public:
	void PrintDesc() override;
	BOOL InputCheck() override;

protected:
private:
	CMonsterSelect();
	virtual ~CMonsterSelect();
private:
	static CMonsterSelect* m_pInstance;
};

