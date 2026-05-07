#include "pch.h"
#include "CGameMap.h"

CGameMap* CGameMap::m_pInstance = nullptr;

CGameMap::CGameMap()
{

}


CGameMap::~CGameMap()
{

}

void CGameMap::Create()
{
	m_pInstance = new CGameMap();
}

CGameMap* CGameMap::Get()
{
	assert(m_pInstance != nullptr);

	return m_pInstance;
}

void CGameMap::Delete()
{
	SAFE_DELETE(m_pInstance);
}

void CGameMap::Setting()
{
	for (size_t Index_Row = 0; Index_Row < ROW_SIZE; ++Index_Row)
	{
		for (size_t Index_Col = 0; Index_Col < COL_SIZE; ++Index_Col)
		{
			// 오른쪽
			if (Index_Row < ROW_SIZE && Index_Col == 0)
			{
				m_Map[Index_Row][Index_Col] = 'W';
			}
			// 아랫쪽
			else if (Index_Row == (ROW_SIZE - 1) && Index_Col < COL_SIZE)
			{
				m_Map[Index_Row][Index_Col] = 'W';
			}
			// 왼쪽
			else if (Index_Row < ROW_SIZE && Index_Col == (COL_SIZE - 1))
			{
				m_Map[Index_Row][Index_Col] = 'W';
			}
			else
			{

				m_Map[Index_Row][Index_Col] = ' ';
			}
		}
	}
}

void CGameMap::Clear()
{
	for (int y = 1; y < ROW_SIZE - 1; ++y)
	{
		for (int x = 1; x < COL_SIZE - 1; ++x)
		{
			m_Map[y][x] = ' ';
		}
	}
}

void CGameMap::Render()
{
	for (size_t Index_Row = 0; Index_Row < ROW_SIZE; ++Index_Row)
	{
		for (size_t Index_Col = 0; Index_Col < COL_SIZE; ++Index_Col)
		{
			std::cout << m_Map[Index_Row][Index_Col];
		}
		std::cout << std::endl;
	}
}




