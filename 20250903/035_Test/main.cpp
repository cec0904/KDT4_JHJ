#include <iostream>

using namespace std;



int main()
{

	const	int		ROW = 5;
	const	int		COL = 5;
	bool			bIsOpend[ROW][COL] = {false,};

	int				iInput = 0;

	//두번째 col은 표시를 해주어야 함
	/*const int s2da[row][col] =
	{
		{1, 2, 3, 4, 5},
		{6, 7, 8, 9, 10},
		{11, 12, 13, 14, 15} 
	};*/

	int** matrix = new int* [ROW];

	// 이중포인터를 이용한 2d array 만드는 방법
	{
		for (int i = 0; i < ROW; i++)
		{
			matrix[i] = new int[COL];
		}
	}
	

	// 값 셋팅
	{
		
		for (int i = 0; i < ROW; i++)
		{
			for (int c = 0; c < COL; c++)
			{
				matrix[i][c] = (((i * COL) + c) + 1);
			}
		}
	}
	

	// 셔플
	{
		for (int y = 4; y > 0; --y)
		{
			for (int x = 4; x > 0; --x)
			{
				int i = rand() % (y + 1);
				int j = rand() % (x + 1);

				int iTemp = matrix[y][x];
				matrix[y][x] = matrix[i][j];
				matrix[i][j] = iTemp;
			}
		}
	}

	while (true)
	{
		// 출력
		system("cls");
		{
			for (int y = 0; y < ROW; y++)
			{
				for (int x = 0; x < COL; x++)
				{
					if (bIsOpend[y][x] == true)
					{
						cout << matrix[y][x] << "\t";
					}
					else
					{
						cout << "*" << "\t";
					}
				}
				cout << endl;
			}
		}

		// 입력
		{
			std::cout << "입력 : ";
			std::cin >> iInput;
		}

		// true *로 출력하기
		{
			for (int y = 0; y < ROW; ++y)
			{
				for (int x = 0; x < COL; ++x)
				{
					// 내가 입력한 값 중에 배열을 뒤져서 있다면 bool 값을 true;
					if (iInput == matrix[y][x])
					{
						bIsOpend[y][x] = true;
					}
				}
			}
		}
	}


	for (int i = 0; i < ROW; i++)
	{
		delete[] matrix[i];
	}

	delete[] matrix;

	return 0;
}