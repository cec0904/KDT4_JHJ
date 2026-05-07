#include "pch.h"

#define ROW_SIZE 5
#define COL_SIZE 5
#define BINGO_LENGTH 12

int iSelectValue = 0;

bool bIsGameLoop = true;

int arrBingoBoard[5][5] =
{

};

bool bIsOpen[5][5] =
{
	false,
};

bool bIsBingo[12] =
{
	false,
};

/// <summary>
/// Computer
/// </summary>

int iComputerSelectValue = 0;

bool bIsLeftRight = false;
bool bIsRightLeft = false;

int iBingoCount = 0;

int iBingoCheckCount = 0;

int main()
{
	// 숫자 담기
	srand((UINT)time(NULL));

	// 1~75까지의 숫자를 배열에 담기
	int numbers[75];
	for (int i = 0; i < 75; i++)
	{
		numbers[i] = i + 1;
	}

	for (int i = 74; i > 0; i--)
	{
		int j = rand() % (i + 1);
		// 값 교환
		int temp = numbers[i];
		numbers[i] = numbers[j];
		numbers[j] = temp;
	}

	int index = 0;
	for (int y = 0; y < ROW_SIZE; ++y)
	{
		for (int x = 0; x < COL_SIZE; ++x)
		{
			arrBingoBoard[y][x] = numbers[index++];
		}
	}

	while (bIsGameLoop == true)
	{
		// Board Print
		system("cls");
		std::cout << "======================================================" << std::endl;
		for (int y = 0; y < ROW_SIZE; ++y)
		{
			for (int x = 0; x < COL_SIZE; ++x)
			{
				std::cout << arrBingoBoard[y][x] << "\t";
			}
			std::cout << std::endl;
		}
		std::cout << "======================================================" << std::endl;

		std::cout << "빙고 수 : " << iBingoCount << std::endl;

		for (int y = 0; y < ROW_SIZE; ++y)
		{
			for (int x = 0; x < COL_SIZE; ++x)
			{
				if (bIsOpen[y][x] == false)
				{
					std::cout << '*' << "\t";
				}
				else if (bIsOpen[y][x] == true)
				{
					std::cout << arrBingoBoard[y][x] << "\t";
				}

			}
			std::cout << std::endl;
			std::cout << std::endl;
		}

		{
			std::cout << "값을 입력해주세요";
			std::cout << ">> ";
			std::cin >> iSelectValue;
		}

		// bIsOpenCheck
		{
			for (int y = 0; y < ROW_SIZE; ++y)
			{
				for (int x = 0; x < COL_SIZE; ++x)
				{
					// 내가 입력한 값 중에 배열을 뒤져서 있다면 bool 값을 true;
					if (iSelectValue == arrBingoBoard[y][x])
					{
						bIsOpen[y][x] = true;
					}
				}
			}
		}

		// Check System
		{
			// 빙고 카운트 초기화
			iBingoCount = 0;

			// 가로 빙고 확인
			for (int y = 0; y < ROW_SIZE; ++y)
			{
				iBingoCheckCount = 0;
				for (int x = 0; x < COL_SIZE; ++x)
				{
					if (bIsOpen[y][x] == true)
					{
						++iBingoCheckCount;
					}
				}

				// 한 행이 모두 열려있으면 빙고
				if (iBingoCheckCount == COL_SIZE)
				{
					bIsBingo[y] = true; // 가로 빙고 0~4
				}
			}

			// 세로 빙고 확인
			for (int x = 0; x < COL_SIZE; ++x)
			{
				iBingoCheckCount = 0;
				for (int y = 0; y < ROW_SIZE; ++y)
				{
					if (bIsOpen[y][x] == true)
					{
						++iBingoCheckCount;
					}
				}

				// 한 열이 모두 열려있으면 빙고
				if (iBingoCheckCount == ROW_SIZE)
				{
					bIsBingo[5 + x] = true; // 세로 빙고 5~9
				}
			}

			// 대각선 빙고 확인 (왼쪽 위 -> 오른쪽 아래)
			iBingoCheckCount = 0;
			for (int i = 0; i < ROW_SIZE; ++i)
			{
				//// [0][0] [0][1]	[0][2]....
				//// [1][0]	[1][1]	[1][2]
				//// [2][0]	[2][1]	[2][2].....



				if (bIsOpen[i][i] == true)
				{
					++iBingoCheckCount;
				}
			}
			if (iBingoCheckCount == ROW_SIZE)
			{
				bIsBingo[10] = true; // 대각선 빙고 10
			}

			// 대각선 빙고 확인 (오른쪽 위 -> 왼쪽 아래)
			iBingoCheckCount = 0;

			//// [0][0] [0][1] [0][2] [0][3] [0][4] [0][5] ....
			//// [1][0] [1][1] [1][2] [1][3] [1][4] [1][5]
			//// [2][0] [2][1] [2][2] [2][3] [2][4] [2][5]

			for (int i = 0; i < ROW_SIZE; ++i)
			{
				if (bIsOpen[i][COL_SIZE - 1 - i] == true)
				{
					++iBingoCheckCount;
				}
			}
			if (iBingoCheckCount == ROW_SIZE)
			{
				bIsBingo[11] = true; // 대각선 빙고 11
			}

			// 총 빙고 수 계산
			for (int i = 0; i < BINGO_LENGTH; ++i)
			{
				if (bIsBingo[i] == true)
				{
					++iBingoCount;
				}

				if (iBingoCount == 5)
				{
					std::cout << "게임 끝" << std::endl;
					system("pause");
					exit(0);
				}
			}
		}

	}
	return 0;
}