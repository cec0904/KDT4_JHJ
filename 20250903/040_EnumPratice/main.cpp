#include <Windows.h>
#include <iostream>

struct _tagCaculateResult
{
public:
	void Print();

public:
	int AddResult = 0;
	int SubResult = 0;
	int MulResult = 0;
	int DivResult = 0;
	int RemainResult = 0;

	// operator 연산자를 따로 만들면 배열처럼 접근이 가능하다.!
	// 공부해볼 것.
};

using CCR = _tagCaculateResult;

/*구조체 안에서도 호출이 가능하다.*/
void Caculate(_In_ int number01, _In_ int number02, _Inout_ _tagCaculateResult& result)
{
	result.AddResult = (number01 + number02);
	result.SubResult = (number01 + number02);
	result.MulResult = (number01 + number02);

	result.DivResult = (number01 / number02);
	result.RemainResult = (number01 % number02);
}

int main()
{
	CCR tCaculate = {};
	Caculate(3, 4, tCaculate);

	tCaculate._tagCaculateResult::Print();

	return 0;
}

void _tagCaculateResult::Print()
{
	std::cout << "더하기 : " << AddResult << std::endl;
	std::cout << "뺴기 : " << SubResult << std::endl;
	std::cout << "곱하기 : " << MulResult << std::endl;
	std::cout << "나누기 : " << DivResult << std::endl;
	std::cout << "나머지 : " << RemainResult << std::endl;
}
