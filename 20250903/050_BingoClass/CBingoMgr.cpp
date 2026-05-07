#include "pch.h"
#include "CBingoMgr.h"

CBingoMgr CBingoMgr::m_Instance = {};

void CBingoMgr::Ready_GameLoop()
{
	BingoInfo.bIsGameLoop = true;
}

void CBingoMgr::Ready_BoardSetting()
{

	for (int y = 0; y < ROW; ++y)
	{
		for (int x = 0; x < COL; ++x)
		{
			arrBingoBoard[y][x] = (y * COL) + x + 1;
		}
	}

}

void CBingoMgr::Ready_Suffle()
{
	for (int y = 4; y > 0; --y)
	{
		for (int x = 4; x > 0; --x)
		{
			int i = rand() % (y + 1);
			int j = rand() % (x + 1);

			int iTemp = arrBingoBoard[y][x];
			arrBingoBoard[y][x] = arrBingoBoard[i][j];
			arrBingoBoard[i][j] = iTemp;
		}
	}
}

void CBingoMgr::Ready_CheckSystem()
{
	// 빙고 카운트 초기화
	BingoInfo.iBingoCount = 0;

	// 가로 빙고 확인
	for (int y = 0; y < ROW; ++y)
	{
		BingoInfo.iBingoCheckCount = 0;
		for (int x = 0; x < COL; ++x)
		{
			if (BingoInfo.bIsOpen[y][x] == true)
			{
				++BingoInfo.iBingoCheckCount;
			}
		}

		// 한 행이 모두 열려있으면 빙고
		if (BingoInfo.iBingoCheckCount == COL)
		{
			BingoInfo.bIsBingo[y] = true; // 가로 빙고 0~4
		}
	}

	// 세로 빙고 확인
	for (int x = 0; x < COL; ++x)
	{
		BingoInfo.iBingoCheckCount = 0;
		for (int y = 0; y < ROW; ++y)
		{
			if (BingoInfo.bIsOpen[y][x] == true)
			{
				++BingoInfo.iBingoCheckCount;
			}
		}

		// 한 열이 모두 열려있으면 빙고
		if (BingoInfo.iBingoCheckCount == ROW)
		{
			BingoInfo.bIsBingo[5 + x] = true; // 세로 빙고 5~9
		}
	}

	// 대각선 빙고 확인 (왼쪽 위 -> 오른쪽 아래)
	BingoInfo.iBingoCheckCount = 0;
	for (int i = 0; i < ROW; ++i)
	{
		//// [0][0] [0][1]	[0][2]....
		//// [1][0]	[1][1]	[1][2]
		//// [2][0]	[2][1]	[2][2].....



		if (BingoInfo.bIsOpen[i][i] == true)
		{
			++BingoInfo.iBingoCheckCount;
		}
	}
	if (BingoInfo.iBingoCheckCount == ROW)
	{
		BingoInfo.bIsBingo[10] = true; // 대각선 빙고 10
	}

	// 대각선 빙고 확인 (오른쪽 위 -> 왼쪽 아래)
	BingoInfo.iBingoCheckCount = 0;

	//// [0][0] [0][1] [0][2] [0][3] [0][4] [0][5] ....
	//// [1][0] [1][1] [1][2] [1][3] [1][4] [1][5]
	//// [2][0] [2][1] [2][2] [2][3] [2][4] [2][5]

	for (int i = 0; i < ROW; ++i)
	{
		if (BingoInfo.bIsOpen[i][COL - 1 - i] == true)
		{
			++BingoInfo.iBingoCheckCount;
		}
	}
	if (BingoInfo.iBingoCheckCount == ROW)
	{
		BingoInfo.bIsBingo[11] = true; // 대각선 빙고 11
	}

	// 총 빙고 수 계산
	for (int i = 0; i < BINGO_LENGTH; ++i)
	{
		if (BingoInfo.bIsBingo[i] == true)
		{
			++BingoInfo.iBingoCount;
		}

		// 승리 조건 체크
		if (BingoInfo.iBingoCount == 5)
		{
			std::cout << "게임 끝" << std::endl;
			system("pause");
			exit(0);
		}
	}
}

void CBingoMgr::Print_Board()
{
	system("cls");
	std::cout << "======================================================" << std::endl;
	for (int y = 0; y < ROW; ++y)
	{
		for (int x = 0; x < COL; ++x)
		{
			std::cout << arrBingoBoard[y][x] << "\t";
		}
		std::cout << std::endl;
	}
	std::cout << "======================================================" << std::endl;

	std::cout << "빙고 수 : " << BingoInfo.iBingoCount << std::endl;

	for (int y = 0; y < ROW; ++y)
	{
		for (int x = 0; x < COL; ++x)
		{
			if (BingoInfo.bIsOpen[y][x] == false)
			{
				std::cout << '*' << "\t";
			}
			else if (BingoInfo.bIsOpen[y][x] == true)
			{
				std::cout << arrBingoBoard[y][x] << "\t";
			}

		}
		std::cout << std::endl;
		std::cout << std::endl;
	}
}

void CBingoMgr::Set_InputValue()
{
	std::cout << "값을 입력해주세요";
	std::cout << ">> ";
	std::cin >> BingoInfo.iSelectValue;
}

void CBingoMgr::Scan_BingoFlags()
{
	for (int y = 0; y < ROW; ++y)
	{
		for (int x = 0; x < COL; ++x)
		{
			// 내가 입력한 값 중에 배열을 뒤져서 있다면 bool 값을 true;
			if (BingoInfo.iSelectValue == arrBingoBoard[y][x])
			{
				BingoInfo.bIsOpen[y][x] = true;
			}
		}
	}
}
