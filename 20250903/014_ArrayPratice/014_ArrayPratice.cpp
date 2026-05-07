#include "pch.h"

#define BIGNGO_LENGTH 25
#define ROW_SIZE 5
#define COL_SIZE 5

int BingoBoard[BIGNGO_LENGTH] = {};

bool bIsOpend[25] = { false, };

bool bIsGameLoop = false;

int iSelectValue = 0;
int iBingoCount = 0;

int main()
{
	bIsGameLoop = true;

	// 빙고판 생성
	{
		for (int y = 0; y < BIGNGO_LENGTH; ++y)
		{
			BingoBoard[y] = (y + 1);
		}
	}

	for (int i = 24; i > 0; i--)
	{
		int j = rand() % (i + 1);
		// 값 교환
		int temp = BingoBoard[i];
		BingoBoard[i] = BingoBoard[j];
		BingoBoard[j] = temp;
	}

	//y = 0;
	//x = 
	// [0][1][2][3][4]
	// [5][6][7][8][9][10]
	//


	while (bIsGameLoop == true)
	{
		system("cls");

		std::cout << iBingoCount << std::endl;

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

		// 입력 시스템
		{
			std::cout << "숫자를 입력하세요." << std::endl;
			std::cout << ">> ";

			std::cin >> iSelectValue;
		}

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

	


	return 0;
}

