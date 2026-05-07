#include "pch.h"
#include "CSnake.h"
#include "SnakeGame/CApple.h"
#include "SnakeGame/CMap.h"

CSnake* CSnake::m_instance = nullptr;

CSnake* CSnake::Get()
{
	assert(m_instance != nullptr);

	return m_instance;
}

void CSnake::Create()
{
	m_instance = new CSnake();
}

void CSnake::Delete()
{
	Safe_Delete(m_instance);
}

CSnake::CSnake()
	:m_SnakeHead({ (ROW_SIZE / 2), ((COL_SIZE) / 2) })
{
	m_SnakeBody.resize(m_SnakeLength); // ó���� 0
}

CSnake::~CSnake()
{

}

void CSnake::Render()
{
	// �� �׸���
	for (int i = 0; i < m_SnakeLength - 1; i++)
	{
		//SnakeBoard[SnakeBody[i].y][SnakeBody[i].x] = 'T';
		CMap::GetMap()[m_SnakeBody[i].iPostionY][m_SnakeBody[i].iPostionX] = 'T';
	}
	CMap::GetMap()[m_SnakeHead.iPostionY][m_SnakeHead.iPostionX] = 'H';
}

void CSnake::Move()
{
	// ���� �Ӹ� ��ġ ����
	POSTION prevHead = m_SnakeHead;

	// ���� ���⿡ ���� �Ӹ� �̵�
	switch (eCurrentDirection)
	{
	case eDirection::UP:
	{
		m_SnakeHead.iPostionY--;
		break;
	}
	case eDirection::DOWN:
	{
		m_SnakeHead.iPostionY++;
		break;
	}
	case eDirection::LEFT:
	{
		m_SnakeHead.iPostionX--;
		break;
	}
	case eDirection::RIGHT:
	{
		m_SnakeHead.iPostionX++;
		break;
	}
	default:
	{
		break;
	}
	}

	// ���� �浹 �˻�
	if (m_SnakeHead.iPostionX <= 0 || m_SnakeHead.iPostionX >= COL_SIZE - 1 ||
		m_SnakeHead.iPostionY <= 0 || m_SnakeHead.iPostionY >= ROW_SIZE - 1)
	{
		CGameManager::Get()->Set_GameLoop(FALSE);

		system("pause");
		return;
	}

	// �ڽ��� ���� �浹 �˻�
	for (int i = 0; i < m_SnakeLength - 1; i++)
	{
		if (m_SnakeHead.iPostionX == m_SnakeBody[i].iPostionX && m_SnakeHead.iPostionY == m_SnakeBody[i].iPostionY)
		{
			CGameManager::Get()->Set_GameLoop(FALSE);

			system("pause");
			return;
		}
	}

	// ����� �Ծ����� Ȯ��
	m_bAteApple = (m_SnakeHead.iPostionX == CApple::Get()->GetPostion().iPostionX && m_SnakeHead.iPostionY == CApple::Get()->GetPostion().iPostionY);

	// �� ���� ������Ʈ
	for (int i = m_SnakeLength - 1; i > 0; i--)
	{
		m_SnakeBody[i] = m_SnakeBody[i - 1];
	}
	m_SnakeBody[0] = prevHead;
}
