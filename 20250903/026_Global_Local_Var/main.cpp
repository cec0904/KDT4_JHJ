#include <Windows.h>
#include <iostream>

using namespace std;

// 전역변수와 함수를 이용해서  계산결과 각각 가져오기

typedef struct _tagResult
{
	int iDest;
	int iSrc;

	int iAddResult;
	int iSubResult;
	int iMulResult;
	int iDivResult;
	int iRemainResult;
}tRESULT, *ptRESULT;


/// <summary>
/// 공용으로 사용하는 구조체(사용자 정의 자료형 전역변수 선언과 동시에 초기화)
/// </summary>
tRESULT g_tCaculateResults = {};

void Set_Add(int _iDest, int _iSrc)
{
	g_tCaculateResults.iAddResult = (_iDest + _iSrc);
}

void Set_Sub(int _iDest, int _iSrc)
{
	g_tCaculateResults.iSubResult = (_iDest - _iSrc);
}

void Set_Mul(int _iDest, int _iSrc)
{
	g_tCaculateResults.iMulResult = (_iDest * _iSrc);
}

void Set_Div(int _iDest, int _iSrc)
{
	if (_iDest == 0 || _iSrc == 0)
	{
		g_tCaculateResults.iDivResult = 0;
	}

	g_tCaculateResults.iDivResult = (_iDest / _iSrc);
}

void Set_Remain(int _iDest, int _iSrc)
{
	if (_iDest == 0 || _iSrc == 0)
	{
		g_tCaculateResults.iRemainResult = 0;
	}

	g_tCaculateResults.iRemainResult = (_iDest % _iSrc);
}

void Print_Result()
{
	std::cout << "===================== Result =====================" << std::endl;
	std::cout << std::endl;

	std::cout << "Add : " << g_tCaculateResults.iAddResult << std::endl;
	std::cout << std::endl;

	std::cout << "Sub : " << g_tCaculateResults.iSubResult << std::endl;
	std::cout << std::endl;

	std::cout << "Mul : " << g_tCaculateResults.iMulResult << std::endl;
	std::cout << std::endl;

	std::cout << "Div : " << g_tCaculateResults.iDivResult << std::endl;
	std::cout << std::endl;

	std::cout << "Remain : " << g_tCaculateResults.iRemainResult << std::endl;
	std::cout << std::endl;

	std::cout << std::endl;
}

int main()
{
	std::cout << "숫자를 입력하세요. >>";
	std::cin >> g_tCaculateResults.iDest >> g_tCaculateResults.iSrc;

	std::cout << std::endl;
	std::cout << std::endl;
	std::cout << "iDest : " << g_tCaculateResults.iDest << "\t" << "iSrc : " << g_tCaculateResults.iSrc << std::endl;
	std::cout << std::endl;

	Set_Add(g_tCaculateResults.iDest, g_tCaculateResults.iSrc);
	Set_Sub(g_tCaculateResults.iDest, g_tCaculateResults.iSrc);
	Set_Mul(g_tCaculateResults.iDest, g_tCaculateResults.iSrc);
	Set_Div(g_tCaculateResults.iDest, g_tCaculateResults.iSrc);
	Set_Remain(g_tCaculateResults.iDest, g_tCaculateResults.iSrc);

	Print_Result();

	return 0;
}