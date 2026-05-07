#include <Windows.h>
#include <iostream>

using namespace std;

/*
	포인터에 const를 사용할 때 위치에 따라 의미가 달라진다.
	const | 포인터 | 변수명 -> 가리키는 대상(객체 or 값) 데이터를 상수화

	그렇다면 포인터 | const | 변수명 -> 포인터가 가리키는 대상을 바꾸지 못함. 즉, 포인터 자체를 상수화

	const | 포인터 | const | 변수명 -> 결론. 둘다 상수화
*/


// const를 매개변수에 사용하면, 읽기 전용으로 사용할 수 있다.
// 즉, 해당 함수를 만든 프로그래머의 의도를 알 수 있다.
// 어떠한 소프트웨어를 개발한다는 것. 그것은 협업을 기반으로 하기 때문에
void Run_Print_Value(_In_ const int* iNumber, const int iMulValue, _Out_ int* _iResult)
{
	std::cout << (*iNumber) << std::endl;

	(*_iResult) = ((*iNumber) * iMulValue);
}

int main()
{
	int iValue01 = 10;
	int iValue02 = 20;

	// 포인터 | const | 변수명 -> 포인터가 가리키는 대상을 바꾸지 못함.
	const int* const pNumber = &iValue01;

	// const | 포인터 | 변수명
	const int* pNumber02 = &iValue02;

	// 관찰만 한다.
	const int* const pNumber03 = &iValue02;

	// 포인터에 const를 붙일 때 주의 사항(무조건 선언과 동시에 초기화를 해야한다.)
	const int* const pNumber04 = &iValue02;

	int iResult = 0;

	int* pResilt = &iResult;

	Run_Print_Value(pNumber, 10, pResilt);

	std::cout << (*pResilt) << std::endl;

	return 0;
}