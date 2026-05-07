#pragma once
#include "CLevel.h"
#include "CMainGame.h"

class CChurch : public CLevel
{
public:
	static void Create();
	static CChurch* Get();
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

	void PrintDesc() override;

protected:

private:
	CChurch();
	virtual ~CChurch();

private:
	static CChurch* m_pInstance;


};

