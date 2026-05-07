#include "pch.h"
#include "CGameManager.h"

#include <SnakeGame/CSnake.h>
#include <SnakeGame/CApple.h>
#include <SnakeGame/CMap.h>

CGameManager* CGameManager::m_instance = nullptr;

CGameManager* CGameManager::Get()
{
	assert(m_instance != nullptr);

	return m_instance;
}

void CGameManager::Create()
{

	m_instance = new CGameManager();
}

void CGameManager::Delete()
{
	Safe_Delete(m_instance);
}

CGameManager::CGameManager()
	: m_pSnake(nullptr)
{
	
}

CGameManager::~CGameManager()
{
	// 스네이크 해제
	CGameManager::Free();
	//std::cout << "소멸자 호출됨!" << std::endl;
}

void CGameManager::GameRun()
{
	if (FAILED(CGameManager::Initialize()) == E_FAIL)
	{
		ERR_BOX("초기화 실패!");
	}

	while (m_bIsGameLoop == TRUE)
	{
		CGameManager::Draw();
		CGameManager::Input();
		CGameManager::Update();
		CGameManager::Time(300);
	}
}

HRESULT CGameManager::Initialize()
{
	m_bIsGameLoop = TRUE;

	CSnake::Create();
	CApple::Create();

	CGameManager::HideCursor();

	CMap::Setting();

	CApple::Get()->CreateApple();

	return S_OK;
}

void CGameManager::Input()
{
	//_kbhit();	=> 키보드가 눌렸는지 확인하는 함수 : 눌렸으면 true, 아니면 false 반환한다. 
	//_getch(); => 눌린 키값을 반환 한다. 

	if (_kbhit())
	{
		int iKey = _getch();

		std::cout << (char)iKey << std::endl;

		switch (iKey)
		{
		case 'W':
		case 'w':
		{
			if (CSnake::Get()->eCurrentDirection != CSnake::eDirection::DOWN) // 현재 아래로 가고 있으면 위로 바로 못 감
			{
				CSnake::Get()->eCurrentDirection = CSnake::eDirection::UP;
			}
			break;
		}
		case 'A':
		case 'a':
		{
			if (CSnake::Get()->eCurrentDirection != CSnake::eDirection::RIGHT)
			{
				CSnake::Get()->eCurrentDirection = CSnake::eDirection::LEFT;
			}
			break;
		}
		case 'S':
		case 's':
		{
			if (CSnake::Get()->eCurrentDirection != CSnake::eDirection::UP)
			{
				CSnake::Get()->eCurrentDirection = CSnake::eDirection::DOWN;
			}
			break;
		}
		case 'D':
		case 'd':
		{
			if (CSnake::Get()->eCurrentDirection != CSnake::eDirection::LEFT)
			{
				CSnake::Get()->eCurrentDirection = CSnake::eDirection::RIGHT;
			}
			break;
		}
		default:
		{
			break;
		}
		}
	}
}

void CGameManager::Free()
{
	CSnake::Delete();
	CApple::Delete();
}

void CGameManager::Update()
{	
	// 뱀 이동하기 호출
	CSnake::Get()->Move();
	// 과일 어떻게 먹었는지 알까? 
	// (뱀이랑 사과가 행과 열이 같으면 과일을 먹은거다.
	// 사과를 먹었다면
	// 과일 생성
	if (CSnake::Get()->GetIsAteApple() == true)
	{
		CSnake::Get()->AddSnakeLength();
		CApple::Get()->CreateApple();
	}	
}

void CGameManager::Draw()
{
	// 콘솔에 그리기
	std::system("cls");

	// 게임판 그리기
	CMap::Render();

	// 뱀 그리기
	CSnake::Get()->Render();
	// 과일 그리기
	CApple::Get()->Render();


}

void CGameManager::Time(const DWORD _dwTimeValue)
{
	Sleep(_dwTimeValue);
}

void CGameManager::HideCursor()
{
	HANDLE out = GetStdHandle(STD_OUTPUT_HANDLE);
	CONSOLE_CURSOR_INFO conCursorInfo;
	GetConsoleCursorInfo(out, &conCursorInfo);

	conCursorInfo.bVisible = false;
	SetConsoleCursorInfo(out, &conCursorInfo);
}
