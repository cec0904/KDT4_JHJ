#include <Windows.h>
#include <iostream>

typedef struct _tagInfo
{
	int iAdd = 0;
	int iSub = 0;
	int iMul = 0;
	int iDiv = 0;
	int iRemain = 0;

}_tagInfo ,&refInfo;


/// <summary>
/// 두 매개변수의 사칙연산을 곱해서 구조체의 멤버변수에 결과값을 넣어줍니다.
/// </summary>
/// 
/// <param name="_iNum01">첫번 째 숫자</param>
/// <param name="_iNum02">두번 째 숫자</param>
/// <param name="_refInfo">결과 값을 담을 구조체</param>
/*void Caculate(_In_ const int _iNum01
			, _In_ const int _iNum02
			, _Inout_ refInfo _refInfo)
{
	_refInfo.iAdd = (_iNum01 + _iNum02);

	_refInfo.iSub = (_iNum01 - _iNum02);

	_refInfo.iMul = (_iNum01 * _iNum02);

	_refInfo.iDiv = (_iNum01 / _iNum02);

	_refInfo.iRemain = (_iNum01 % _iNum02);
}*/

void Caculate(
	_Inout_ refInfo _ref
	, _In_ const int _Number01
	, _In_ const int _Number02)
{
	_ref.iAdd = (_Number01 + _Number02);

	_ref.iSub = (_Number01 - _Number02);

	_ref.iMul = (_Number01 * _Number02);

	_ref.iDiv = (_Number01 / _Number02);

	_ref.iRemain = (_Number01 % _Number02);
}

/// <summary>
/// 해당 구조체의 멤버변수의 값을 출력해주는 함수입니다.
/// </summary>
/// 
/// <param name="_refInfo">결과 값이 담긴 구조체</param>
void Print(_In_ const refInfo _refInfo)
{
	std::cout << "더하기 : " << _refInfo.iAdd << std::endl;

	std::cout << "빼기	: " << _refInfo.iSub << std::endl;

	std::cout << "곱하기 : " << _refInfo.iMul << std::endl;

	std::cout << "나누기 : " << _refInfo.iDiv << std::endl;

	std::cout << "나머지 : " << _refInfo.iRemain << std::endl;
}

/// <summary>
/// 진입점 함수
/// </summary>
/// <returns>0</returns>

void Bingo(int(&arr)[25])
{

}

int main()
{
	_tagInfo tInfo = {};

	refInfo refInfo = tInfo;

	Caculate(refInfo, 50, 20);

	Print(refInfo);

	return 0;
}