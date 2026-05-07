#pragma once
#include "CMainGame.h"
#include "CLevel.h"

class CLose : public CLevel
{
public:
	static void Create();
	static CLose* Get();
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
	CLose();
	virtual ~CLose();
private:
	static CLose* m_pInstance;
};

