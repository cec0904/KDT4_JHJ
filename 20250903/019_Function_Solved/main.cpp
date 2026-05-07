#include <Windows.h>
#include <iostream>

using namespace std;


int addFunc(int _iNumber1, int _iNumber2)
{
	int  iResult = _iNumber1 + _iNumber2;

	return iResult;
}

int SubFunc(int _iNumber1, int _iNumber2)
{
	int iResult = _iNumber1 - _iNumber2;

	return iResult;
}

int MulFunc(int _iNumber1, int _iNumber2)
{
	int iResult = _iNumber1 * _iNumber2;

	return iResult;
}

int DivFunc(int _iNumber1, int _iNumber2)
{
	if (_iNumber1 == 0 || _iNumber2 == 0)
	{
		return 0;
	}
	else
	{
		int iResult = _iNumber1 / _iNumber2;

		return iResult;
	}
}

int ReMainFunc(int _iNumber1, int _iNumber2)
{
	if (_iNumber1 == 0 || _iNumber2 == 0)
	{
		return 0;
	}
	else
	{
		int iResult = _iNumber1 % _iNumber2;

		return iResult;
	}
}

int main()
{
	int iNumber1 = 5;
	int iNumber2 = 10;

	std::cout << addFunc(iNumber1, iNumber2) << std::endl;
	std::cout << SubFunc(iNumber1, iNumber2) << std::endl;
	std::cout << MulFunc(iNumber1, iNumber2) << std::endl;
	std::cout << DivFunc(iNumber1, iNumber2) << std::endl;
	std::cout << ReMainFunc(iNumber1, iNumber2) << std::endl;

	return 0;
}