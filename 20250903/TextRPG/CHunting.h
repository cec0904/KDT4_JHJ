#pragma once
#include "CMainGame.h"
#include "CLevel.h"

class CHunting : public CLevel
{
public:
	static void Create();
	static CHunting* Get();
	static void Delete();

public:
	BOOL& GetGameLoop()
	{
		return m_bIsGameLoop;
	}

	void SetGameLoop(const BOOL& _Loop)
	{
		m_bIsGameLoop = _Loop;
	}

public:
	void PrintDesc() override;
	BOOL InputCheck() override;

protected:

private:
	CHunting();
	virtual ~CHunting();
private:
	static CHunting* m_pInstance;
};

