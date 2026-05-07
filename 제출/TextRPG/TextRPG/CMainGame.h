#pragma once
#include "Define.h"

class CMainGame
{
private:
	friend class CMainMenu;
	friend class CJobSelect;
	friend class CVillage;
	friend class CMonsterSelect;
	friend class CHunting;

	friend class CWin;
	friend class CLose;
	friend class CDraw;
	friend class CShop;
	friend class CInventory;
	friend class CChurch;

	friend class CFileSave;
	friend class CFileLoad;


public:
	static CMainGame& Get_Instance()
	{
		
		return CMainGame::m_pInstance;
	}

	HRESULT Initialize();
	void Run();

private:
	void Free();

public:
	BOOL&	GetGameLoop()
	{
		return m_bIsGameLoop;
	}

	void	SetGameLoop(const BOOL& _bIsTrue)
	{
		m_bIsGameLoop = _bIsTrue;
	}

	void	SetGameLogicState(GAME_LOGIC _eLogicState)
	{
		m_eGameLogicState = _eLogicState;
	}

	GAME_LOGIC& GetGameLogicState()
	{
		return m_eGameLogicState;
	}

protected:

private:
	CMainGame();
	virtual ~CMainGame();

private:
	static BOOL WINAPI ConsoleEventHandler(DWORD _dwMessage);

private:
	static CMainGame m_pInstance;

	GAME_LOGIC m_eGameLogicState = GAME_LOGIC::NONE;
	BOOL	m_bIsGameLoop = FALSE;
	INT		m_iInput = 0;
};

