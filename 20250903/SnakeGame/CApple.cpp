#include "pch.h"
#include "CApple.h"
#include "CMap.h"

CApple* CApple::m_instance = nullptr;


CApple::CApple()
{

}

CApple::~CApple()
{

}

void CApple::Render()
{
	// ��� �׸���
	CMap::GetMap()[CApple::Get()->GetPostion().iPostionY][CApple::Get()->GetPostion().iPostionX] = 'A';
}

CApple* CApple::Get()
{
	assert(m_instance != nullptr);

	return m_instance;
}

void CApple::Create()
{
	m_instance = new CApple();
}

void CApple::Delete()
{
	Safe_Delete(m_instance);
}

void CApple::CreateApple()
{
	// ���� ��ġ�� ��� ���� (���� ���� ���ؼ�)
	srand(static_cast<unsigned int>(time(nullptr)));

	int x, y;
	do {
		x = rand() % (COL_SIZE - 2) + 1;  // 1 ~ (COL_SIZE-2) ������ ���� ��
		y = rand() % (ROW_SIZE - 2) + 1;  // 1 ~ (ROW_SIZE-2) ������ ���� ��

		// ��� �浹 �˻�� ���� (������ �� ����)
	} while (CMap::GetMap()[y][x] != ' '); // �� �������� ����

	m_Postion.iPostionX = x;
	m_Postion.iPostionY = y;
}
