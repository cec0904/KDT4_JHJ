#include "pch.h"

int iIndexValueOne = 0;
int iIndexValueTwo = 0;

int iTemp01 = 0;
int iTemp02 = 0;

int ixPos = 0;
int iyPos = 0;

int iValue = 0;
int iWinCount = 0;

bool bIsLoop = true;
bool bSwitching = false;

std::vector<int> vecList = 
{1, 2, 3, 4, 5
, 6, 7, 8, 9, 10
, 1, 2, 3, 4, 5 
,6, 7, 8, 9, 10};

char chArr[20] = 
{
	'\0',
};

bool IsSwitch[20] = { false, };

int main()
{
	// Random
	{
		std::random_device rd;
		std::mt19937_64 RandomDevice(rd());

		std::shuffle(vecList.begin(), vecList.end(), RandomDevice);
	}
	// char Array
	{
		for (int y = 0; y < 20; ++y)
		{
			chArr[y] = '*';
		}
	}
	
	// GameLoop
	{
		while (bIsLoop == true)
		{
			system("cls");

			// Answer Board Print
			for (int z = 0; z < 20; ++z)
			{
				std::cout << vecList[z] << " ";

				if (z == 9)
				{
					std::cout << std::endl;
				}
			}

			std::cout << std::endl;

			// Postiton 초기화
			{
				ixPos = 0;
				iyPos = 0;
			}
			
			// Game Board Print
			for (int y = 0; y < 20; ++y)
			{
				if (IsSwitch[y] == true)
				{
					std::cout << vecList[y] << " ";
				}
				else if (IsSwitch[y] == false)
				{
					std::cout << chArr[y] << " ";
				}
				if (y == 9)
				{
					std::cout << std::endl;
				}
			}
			std::cout << std::endl;

			// Game Input Logic
			{
				std::cout << "값을 입력해주세요" << std::endl;
				std::cin >> iIndexValueOne >> iIndexValueTwo;
			}
			
			// Check
			for (int z = 0; z < vecList.size(); ++z)
			{
				if (iIndexValueOne == z)
				{
					iTemp01 = vecList[z];
					IsSwitch[z] = true;
					iyPos = z;
				}

				else if (iIndexValueTwo == z)
				{
					iTemp02 = vecList[z];
					IsSwitch[z] = true;
					ixPos = z;
				}
			}

			// WinCount Increase
			if (iTemp01 == iTemp02)
			{
				++iWinCount;
				std::cout << "횟수 : " << iWinCount << std::endl;
				system("pause");
			}

			// Retry Board Print
			else if (iTemp01 != iTemp02)
			{
				system("cls");
				for (int y = 0; y < 20; ++y)
				{
					if (IsSwitch[y] == true)
					{
						std::cout << vecList[y] << " ";
					}
					else if (IsSwitch[y] == false)
					{
						std::cout << chArr[y] << " ";
					}
					if (y == 9)
					{
						std::cout << std::endl;
					}
				}
				std::cout << std::endl;

				system("pause");

				IsSwitch[ixPos] = false;
				IsSwitch[iyPos] = false;
			}

			// Game Exit Logic
			if (iWinCount == 5)
			{
				std::cout << "게임을 종료합니다." << std::endl;
				system("pause");

				return 0;
			}
		}
	}
		
}