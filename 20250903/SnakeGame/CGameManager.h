#pragma once
#include <windows.h>

//class CSnake; <- 완전 전방선언
// 전방선언으로 사용한다면, 포인터타입으로 멤버변수를 사용해야한다.
class CGameManager
{
public:
	static CGameManager* Get();
	static void Create();
	static void Delete();

public:
	CGameManager();
	~CGameManager();


public:
	void GameRun();
	HRESULT Initialize();
	void Update();
	void Draw();
	void Time(const DWORD _dwTimeValue);

	void HideCursor();
	void Input();

	void Free();

	BOOL& Get_GameLoop()
	{
		return m_bIsGameLoop;
	}

	void Set_GameLoop(BOOL _bSetLoop)
	{
		m_bIsGameLoop = _bSetLoop;
	}

protected:

private:
	static CGameManager* m_instance;

private:
	// 부분 전방선언
	class CSnake* m_pSnake;

	BOOL m_bIsGameLoop = FALSE;

};

