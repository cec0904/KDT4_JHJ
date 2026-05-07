#include <iostream>
#include <Windows.h>

//5! = 120


int SetFatorial(int _iValue)
{
	
	if (_iValue <= 1)
	{
		return 1;
	}

	int iResult = _iValue * SetFatorial(_iValue - 1);

	return iResult;
}

int main()
{
	int iNumber = 5;
	int iResult = 0;

	std::cin >> iNumber;

	iResult  = SetFatorial(iNumber);


	printf_s("%d!의 값은 %d 입니다. \n", iNumber, iResult);

	return 0;
}