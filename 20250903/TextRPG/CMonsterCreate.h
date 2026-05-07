#pragma once
#include "CMainGame.h"
#include "CLevel.h"

class CMonsterCreate : public CLevel
{


public:
	static void Create();
	static CMonsterCreate* Get();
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

protected:

private:
	CMonsterCreate();
	virtual ~CMonsterCreate();

private:
	static CMonsterCreate* m_pInstance;
};

