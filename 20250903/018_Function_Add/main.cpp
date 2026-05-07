#include <Windows.h>
#include <iostream>

using namespace std;


int Ready_Print_Add(int _iDest, int _iSrc)
{
	return (_iDest + _iSrc);
}

int Ready_Print_Sub(int _iDest, int _iSrc)
{
	return (_iDest - _iSrc);
}

int Ready_Print_Mul(int _iDest, int _iSrc)
{
	return (_iDest * _iSrc);
}

int Ready_Print_Div(int _iDest, int _iSrc)
{
	return (_iDest / _iSrc);
}

int Ready_Print_Remain(int _iDest, int _iSrc)
{
	return (_iDest % _iSrc);
}

int main()
{
	int iSrc = 30;
	int iDest = 10;

	int iResult = 0;

	// 더하기 함수 호출
	iResult = Ready_Print_Add(iSrc, iDest);

	std::cout << "더하기 결과 값: " << iResult << std::endl;
	std::cout << std::endl;

	// 빼기 함수 호출
	iResult = Ready_Print_Sub(iSrc, iDest);

	std::cout << "빼기 결과 값: " << iResult << std::endl;
	std::cout << std::endl;

	// 곱하기 함수 호출
	iResult = Ready_Print_Mul(iSrc, iDest);

	std::cout << "곱하기 결과 값: " << iResult << std::endl;
	std::cout << std::endl;

	// 나누기 함수 호출
	iResult = Ready_Print_Div(iSrc, iDest);

	std::cout << "나누기 결과 (몫)값: " << iResult << std::endl;
	std::cout << std::endl;

	// 나머지 함수 호출
	iResult = Ready_Print_Remain(iSrc, iDest);

	std::cout << "나머지 결과 값: " << iResult << std::endl;
	std::cout << std::endl;

	return 0;
}