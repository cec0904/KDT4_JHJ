#include <Windows.h>
#include <iostream>

using namespace std;

// 1 1 2 3 5 8

int SetFibo(int _iNumber)
{
	
	// 이것보다는
	/*if (_iNumber == 1)
	{
		return 1;
	}
	else if (_iNumber == 0)
	{
		return 0;
	}*/

	// 어차피 1 또는 0 이니까 이게 더 깔끔한 것 같은데?
	if (_iNumber <= 1)
	{
		return _iNumber;
	}

	return SetFibo(_iNumber - 2) + SetFibo(_iNumber - 1);
}

int main()
{
	int iNumber = 6;

	int iResult = SetFibo(iNumber);

	std::cout << "피보나치" << iNumber << "번의 수는" << iResult << "입니다." << std::endl;


	return 0;
}