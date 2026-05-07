#pragma once
#include "CMainGame.h"
#include "CLevel.h"

class CMainMenu : public CLevel
{
public:
	static void Create();
	static CMainMenu* Get();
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
	void Ready_Print_Title();

protected:

private:
	CMainMenu();
	virtual ~CMainMenu();

private:
	static CMainMenu* m_pInstace;
};

