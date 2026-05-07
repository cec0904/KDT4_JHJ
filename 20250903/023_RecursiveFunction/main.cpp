#include <Windows.h>
#include <iostream>

// 5 * 4 * 3 * 2 * 1

int Fatorial(int _iValue) // 무한하게 호출하면 안된다.
{
	if (_iValue == 0)
	{
		return 1;
	}

 return (_iValue * Fatorial(_iValue - 1));
}

int main()
{
	int iNumber = 3;
	int iValue = Fatorial(iNumber);

	std::cout << iNumber << "!" << ": " << iValue << std::endl;

	return 0;
}