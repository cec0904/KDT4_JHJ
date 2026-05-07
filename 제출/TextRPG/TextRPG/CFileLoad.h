#pragma once
#include "CLevel.h"
#include "CMainGame.h"

class CFileLoad : public CLevel
{
private:
	friend class CInventory;
public:
	static void Create();
	static CFileLoad* Get();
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

	virtual void PrintDesc() override;

public:
	bool LoadDataAndToPlayer();

protected:

private:
	CFileLoad();
	virtual ~CFileLoad();

private:
	static CFileLoad* m_pInstance;
	
};

