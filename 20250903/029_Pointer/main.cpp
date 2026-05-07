#include <Windows.h>
#include <iostream>

//using namespace std;
using namespace::std;

/*
* Pointer에 대해서
* 쉽게 말하자면, 메모리를 저장하는 변수다.
* 
* 다른 변수나 객체의 주소를 들고있는(가지고 있는) 변수이다.
*/

typedef struct tagTest
{
	double d1; // 8byte
	double d2;
	double d3;
	double d4;
	double d5;
	double d6;

}tTEST, *ptTest;


void ChangeNumber(int* _pNumber)
{
	(*_pNumber) += 100;
}

void SetArrValue(int arr[], int _iCount)
{
	for (int y = 0; y < _iCount; ++y)
	{
		arr[y] += 1;
	}
}

void Print_Matrix(int* _arr, int _iYCount, int _iXCount)
{
	for (int y = 0; y < _iYCount; ++y)
	{
		for (int x = 0; x < _iXCount; ++x)
		{
			std::cout << (*_arr + y * _iXCount + x) << " ";
		}
	}
}

void SizeCheck(tTEST _tSizeCheck)
{
	cout << sizeof(_tSizeCheck) << endl;
}

void SizeCheck(tTEST* _tSizeCheck)
{
	cout << sizeof(_tSizeCheck) << endl;
}

int main()
{
	{
		//	int*	->	int		포인터
		//	char*	->	char	포인터
		//	float*	->	float	포인터

		// & : 주소를 알려주는 연산자(엔퍼샌드) -> &변수명
	}

	/*{
		int iNumber = 100; // iNumber라는 공간을 할당 받는다.

		std::cout << "iNumber :" << iNumber << std::endl;

		// "piPtr"은 iNumber의 주소를 가리킨다.
		int* piPtr = nullptr;
		piPtr = &iNumber; 

		std::cout << "piPtr :" << piPtr << std::endl;


		ChangeNumber(&iNumber);

		std::cout << "iNumber : " << iNumber << std::endl;
	}*/

	int arr[3] = { 0, 1, 2 };
	// 즉, 배열의 이름은 배열의 시작주소이다.
	//SetArrValue(arr, 3);

	//for (int y = 0; y < 3; ++y)
	//{
	//	std::cout << arr[y] << " ";
	//}

	int arrMatrix[2][3] =
	{
		{1, 2, 3},
		{4, 5, 6}
	};

	tTEST Test = {};

	ptTest pTest = &Test;

	/*
	* 데이터 버스 키워드로 공부.
	* x64 -> 포인터 크기 8바이트
	* x86 -> 포인터 크기 4바이트
	* 
	* 한번에 전달할 수 있는 크기
	*
	* 주소 값으로 너가 볼 수 있게 하면, 그 만큼 비용이 가성비가 있다.(즉, 복사비용 아낄려고)
	*/

	Print_Matrix(*arrMatrix, 2, 3);

	SizeCheck(Test);
	SizeCheck(pTest);

	return 0;
}