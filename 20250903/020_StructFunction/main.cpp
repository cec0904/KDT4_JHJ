#include <iostream>
#include <Windows.h>

// 향후 Windows API와의 호환을 위해서
// 구조체는 이렇게 짜는 것이 좋음.
typedef struct _tagResult
{
	int iAdd = 0;
	int iSub = 0;
	int iMul = 0;
	int iDiv = 0;
	int iRemain = 0;
} tRESULT, * ptRESULT;

tRESULT Ready_Caculate(int _iDest, int _iSrc)
{
	tRESULT tTemp;

	// ZeroMemory를 이용하여, 데이터 메모리를 0으로 싹 민다.
	ZeroMemory(&tTemp, sizeof(tTemp));

	tTemp.iAdd  =	(_iDest + _iSrc);
	tTemp.iSub	=	(_iDest - _iSrc);
	tTemp.iMul	=	(_iDest * _iSrc);

	// 나누기는 0으로 나눌 수 없음.
	if (_iDest == 0 || _iSrc == 0)
	{
		tTemp.iDiv = 0;
	}
	else
	{
		tTemp.iDiv = (_iDest / _iSrc);
	}
	
	// 나머지는 또한 나누기의 기반이기 떄문에, 0으로 나눌 수 없음.
	if (_iDest == 0 || _iSrc == 0)
	{
		tTemp.iRemain = 0;
	}
	else
	{
		tTemp.iRemain = (_iDest % _iSrc);
	}


	return tTemp;
}

int main(void)
{
	tRESULT tResults;

	// ZeroMemory를 이용하여, 데이터 메모리를 0으로 싹 민다.
	ZeroMemory(&tResults, sizeof(tResults));

	int iNumber01 = 30;
	int iNumber02 = 10;

	tResults = Ready_Caculate(iNumber01, iNumber02);

	std::cout << "더하기" << std::endl;
	std::cout << tResults.iAdd << std::endl;

	std::cout << "빼기" << std::endl;
	std::cout << tResults.iSub << std::endl;

	std::cout << "곱하기" << std::endl;
	std::cout << tResults.iMul << std::endl;

	std::cout << "나누기" << std::endl;
	std::cout << tResults.iDiv << std::endl;

	std::cout << "나머지" << std::endl;
	std::cout << tResults.iRemain << std::endl;

	return 0;
}