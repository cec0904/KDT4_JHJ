#include "pch.h"
#include <vector>
#include <variant>



// 템플릿 함수
// 실시간으로 생성할 수 있도록 해주어서, 각 매개변수의 타입을 만들 필요없이 자동으로 싹싹 된다.
// 즉, "하나의 자료형에 국한하지 않고, 일반화 하여 만들어 주는 기능이다."

// T로 치환한다.
template <typename T>
T add(T _dest, T _src)
{// TODO 가나다라

	T iResult = _dest + _src;

	return iResult;
}

// 자료형 1개 버전
template <typename T>
T Sub(T _dest, T _src)
{
	T iResult = _dest - _src;

	return iResult;
}

template <typename T>
T Mul(T _dest, T _src)
{
	T iResult = _dest * _src;

	return iResult;
}

template <typename T>
T Div(T _dest, T _src)
{
	T iResult = _dest / _src;

	return iResult;
}

//template <typename T1, typename T2>
//T1 AddFunc(T1 _dest, T2 _src)
//{
//	T1 iResult = _dest + _src;
//
//	return iResult;
//}

// 클래스도 템플릿으로 만들 수 있다.
template <typename T>

class CNumbers
{

public:
	void Add()
	{

	}

private:
	std::vector<T> myNumbers;
};

int main()
{
	INT A = 0;
	INT B = 0;
	std::cin >> A >> B;

	add(A, B);

	Sub(A, B);

	Mul(A, B);

	Div(A, B);

	return 0;
}

