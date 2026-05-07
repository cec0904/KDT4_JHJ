#pragma once
#include "CMainGame.h"
#include "CLevel.h"

class CDraw : public CLevel 
{
public:
	static void Create();
	static CDraw* Get();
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
	static CDraw* m_pInstace;
};

