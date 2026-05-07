#include "pch.h"

#define BIGNGO_LENGTH 25
#define ROW_SIZE 5
#define COL_SIZE 5

bool bIsOpend[25] = { false, };

bool bIsGameLoop = false;

int iSelectValue = 0;
int iBingoCount = 0;

bool Ready_Init(int BingoBoard[])
{
	bIsGameLoop = true;

	// 빙고판 생성
	{
		for (int y = 0; y < BIGNGO_LENGTH; ++y)
		{
			BingoBoard[y] = (y + 1);
		}
	}

	// 값 교환
	{
		for (int i = 24; i > 0; i--)
		{
			int j = rand() % (i + 1);
			// 값 교환
			int temp = BingoBoard[i];
			BingoBoard[i] = BingoBoard[j];
			BingoBoard[j] = temp;
		}
	}

	return true;
}

void Ready_BingoPrint(int BingoBoard[])
{
	system("cls");

	std::cout << "빙고 카운트 : " << iBingoCount << std::endl;

	// 정답지
	{
		std::cout << "정답지 " << std::endl;
		for (int y = 0; y < BIGNGO_LENGTH; ++y)
		{

			std::cout << BingoBoard[y] << "\t";

			if (y == 4 || y == 9 || y == 14 || y == 19 || y == 24)
			{
				std::cout << std::endl;
				std::cout << std::endl;
			}
		}
		std::cout << std::endl;
		std::cout << std::endl;
	}

	// 출력
	{
		for (int y = 0; y < BIGNGO_LENGTH; ++y)
		{
			if (bIsOpend[y] == true)
			{
				std::cout << BingoBoard[y] << "\t";
			}
			else
			{
				std::cout << '*' << "\t";
			}

			if (y == 4 || y == 9 || y == 14 || y == 19 || y == 24)
			{
				std::cout << std::endl;
				std::cout << std::endl;
			}
		}
	}

}

void Ready_BingoCheck(int BingoBoard[])
{
	{
		// 빙고 체크 시스템 (전체 재구현)
		{
			for (int y = 0; y < BIGNGO_LENGTH; ++y)
			{
				if (iSelectValue == BingoBoard[y])
				{
					bIsOpend[y] = true;
				}
			}

			// 카운트 초기화
			iBingoCount = 0;

			// 1. 행 체크 (5가지 경우)
			for (int row = 0; row < ROW_SIZE; ++row)
			{
				bool isRowComplete = true;
				for (int col = 0; col < COL_SIZE; ++col)
				{
					int index = row * COL_SIZE + col;
					if (!bIsOpend[index])
					{
						isRowComplete = false;
						break;
					}
				}
				if (isRowComplete)
					++iBingoCount;
			}

			// 2. 열 체크 (5가지 경우)
			for (int col = 0; col < COL_SIZE; ++col)
			{
				bool isColComplete = true;
				for (int row = 0; row < ROW_SIZE; ++row)
				{
					int index = row * COL_SIZE + col;
					if (!bIsOpend[index])
					{
						isColComplete = false;
						break;
					}
				}
				if (isColComplete)
					++iBingoCount;
			}

			// 3. 주 대각선 체크 (왼쪽 위 -> 오른쪽 아래)
			bool isMainDiagComplete = true;
			for (int i = 0; i < ROW_SIZE; ++i)
			{
				int index = i * COL_SIZE + i; // (0,0), (1,1), (2,2), (3,3), (4,4)
				if (!bIsOpend[index])
				{
					isMainDiagComplete = false;
					break;
				}
			}
			if (isMainDiagComplete)
				++iBingoCount;

			// 4. 부 대각선 체크 (오른쪽 위 -> 왼쪽 아래)
			bool isSubDiagComplete = true;
			for (int i = 0; i < ROW_SIZE; ++i)
			{
				int index = i * COL_SIZE + (COL_SIZE - 1 - i); // (0,4), (1,3), (2,2), (3,1), (4,0)
				if (!bIsOpend[index])
				{
					isSubDiagComplete = false;
					break;
				}
			}
			if (isSubDiagComplete)
				++iBingoCount;
		}
	}
}

void Ready_Input()
{
	// 입력 시스템
	{
		std::cout << "숫자를 입력하세요." << std::endl;
		std::cout << ">> ";

		std::cin >> iSelectValue;
	}
}

void CMainGame(int BingoBoard[])
{
	// 1. 셋팅
	if ((!Ready_Init(BingoBoard)) == true)
	{
		MessageBox(nullptr, TEXT("초기화 실패"), TEXT("초기화 실패"), MB_ICONERROR | MB_OK);
		__debugbreak();
	}

	while (bIsGameLoop == true)
	{
		// 2. 게임보드 출력
		Ready_BingoPrint(BingoBoard);

		// 3. 입력
		Ready_Input();


		// 4. 출력
		Ready_BingoCheck(BingoBoard);
	}
}


int main()
{
	int BingoBoard[BIGNGO_LENGTH] = {};

	CMainGame(BingoBoard);

	return 0;
}