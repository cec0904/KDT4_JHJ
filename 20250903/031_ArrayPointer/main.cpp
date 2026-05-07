#include <Windows.h>
#include <iostream>


using namespace std;


/*void Set_ArrayVlaues(int* _arr, int _arrSize)
{
	for (int y = 0; y < _arrSize; ++y)
	{
		*(_arr + y) += (y + 1);
	}
}*/

/*void Print_Array(int* _arr, int _arrSize)
{
	for (int y = 0; y < _arrSize; ++y)
	{
		std::cout << (_arr + y) << " ";
	}
}*/


// 읽는 사람이 좀 더 편하게(명시적으로 배열 받는다고 표현할 수도 있다.
void Set_ArrayVlaues(int _arr[], const int _arrSize)
{
	for (int y = 0; y < _arrSize; ++y)
	{
		*(_arr + y) += (y + 1);
	}
}

void Print_Array(int _arr[], const int _arrSize)
{
	for (int y = 0; y < _arrSize; ++y)
	{
		std::cout << *(_arr + y) << " ";
	}
}

void Set_MulteArray(int _arr[][5], const int _iRow, const int _iCol)
{
	for (int y = 0; y < _iRow; ++y)
	{
		for (int x = 0; x < _iCol; ++x)
		{
			_arr[y][x] = (y * _iCol + x) + 1;
		}
	}
}


int main()
{
	int arriNumbers[5] = { 1,2,3,4,5 };

	int* pArray = arriNumbers;

	/*(std::cout << "arriNumbers[0] 주소 : \t" << &arriNumbers[0] << std::endl;
	std::cout << "arriNumbers 주소 : \t" << arriNumbers << std::endl;
	std::cout << "pArray 주소 : \t\t" << pArray << std::endl;*/


	/*std::cout << "arriNumbers + 1 주소 : " << arriNumbers + 1 << std::endl*/;

	// printf_s("arriNumber[0] 주소 : %d\n", arriNumbers);
	// printf_s("arriNumber + 1 주소 : %d\n", arriNumbers + 1);


	// 상수
	// 상수는 변하지 않는 것
	const int ArraySize = 5;

	int iArrayNum[ArraySize] = {};

	int iArrayNumber[3][5] = 
	{

	};

	// 배열의 이름은 시작주소이기 떄문에 &을 안 붙여도 된다.
	//Set_ArrayVlaues(iArrayNum, ArraySize);
	//Print_Array(iArrayNum, ArraySize);

	Set_MulteArray(iArrayNumber, 3, 5);



	return 0;
}