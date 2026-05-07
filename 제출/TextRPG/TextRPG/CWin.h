#pragma once
#include "CMainGame.h"
#include "CLevel.h"

class CWin : public CLevel
{
public:
	static void Create();
	static CWin* Get();
	static void Delete();

public:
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
	CWin();
	virtual ~CWin();
private:
	static CWin* m_pInstance;
};

