#include "pch.h"
#include "CMap.h"

std::vector<std::vector<CHAR>> CMap::vecMap(40, std::vector<CHAR>(40, '\0'));


void CMap::Setting()
{
	for (size_t Index_Row = 0; Index_Row < ROW_SIZE; ++Index_Row)
	{
		for (size_t Index_Col = 0; Index_Col < COL_SIZE; ++Index_Col)
		{
			// 위쪽
			if (Index_Row == 0 && Index_Col < COL_SIZE)
			{
				vecMap[Index_Row][Index_Col] = 'B';
			}
			// 오른쪽
			else if (Index_Row < ROW_SIZE && Index_Col == 0)
			{
				vecMap[Index_Row][Index_Col] = 'B';
			}
			// 아랫쪽
			else if (Index_Row == (ROW_SIZE - 1) && Index_Col < COL_SIZE)
			{
				vecMap[Index_Row][Index_Col] = 'B';
			}
			// 왼쪽
			else if (Index_Row < ROW_SIZE && Index_Col == (COL_SIZE - 1))
			{
				vecMap[Index_Row][Index_Col] = 'B';
			}
			else
			{

				vecMap[Index_Row][Index_Col] = ' ';
			}
		}
	}
}

void CMap::Render()
{
	for (size_t Index_Row = 0; Index_Row < ROW_SIZE; ++Index_Row)
	{
		for (size_t Index_Col = 0; Index_Col < COL_SIZE; ++Index_Col)
		{
			std::cout << vecMap[Index_Row][Index_Col];
		}
		std::cout << std::endl;
	}

	// 클리어
	CMap::ClearMap();
}

void CMap::ClearMap()
{
	for (int y = 1; y < ROW_SIZE - 1; ++y)
	{
		for (int x = 1; x < COL_SIZE - 1; ++x)
		{
			vecMap[y][x] = ' ';
		}
	}
}

std::vector<std::vector<CHAR>>& CMap::GetMap()
{
	return vecMap;
}

