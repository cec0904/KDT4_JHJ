#include <Windows.h>
#include <iostream>

void ChangeNumber(int* _pNumber)
{
	(*_pNumber) += 100;
	std::cout << (*_pNumber) << std::endl;

	(*_pNumber) -= 100;
	std::cout << (*_pNumber) << std::endl;

	(*_pNumber) /= 100;
	std::cout << (*_pNumber) << std::endl;

	(*_pNumber) *= 100;

	std::cout << (*_pNumber) << std::endl;

	(*_pNumber) ^= 100;

	std::cout << (*_pNumber) << std::endl;

	(*_pNumber) %= 100;

	std::cout << (*_pNumber) << std::endl;
}

int main()
{
	int iNumber = 100;

	ChangeNumber(&iNumber);

	return 0;
}