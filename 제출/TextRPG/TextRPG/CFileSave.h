#pragma once

#include "CLevel.h"
#include "CMainGame.h"

class CFileSave : public CLevel
{
public:

public:
	static void Create();
	static CFileSave* Get();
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
	void Ready_PlayerDataToStruct();
	void PrintDesc() override;
protected:

private:
	CFileSave();
	virtual ~CFileSave();

private:
	static CFileSave* m_pInstance;

};

