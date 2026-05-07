#pragma once
#include <SnakeGame/Snake_Struct.h>

class CSnake
{
public:
	friend class CGameManager;
	enum class eDirection
	{
		NONE,
		UP,
		RIGHT,
		DOWN,
		LEFT,
	};

public:
	static CSnake* Get();
	static void Create();
	static void Delete();

public:
	CSnake();
	~CSnake();

	void Render();
	void Move();

	BOOL& GetIsAteApple()
	{
		return m_bAteApple;
	}

	void AddSnakeLength()
	{
		++m_SnakeLength;
		m_SnakeBody.push_back({}); // ���� ũ�� ����
	}

protected:


private:
	static CSnake* m_instance;
	// �밡��
	POSTION	m_SnakeHead = { (ROW_SIZE / 2), ((COL_SIZE) / 2) };
	std::vector<POSTION> m_SnakeBody = {};

	eDirection eCurrentDirection = eDirection::NONE;
	
	UINT m_SnakeLength = 1;

	BOOL m_bAteApple = FALSE;
};

