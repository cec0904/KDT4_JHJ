#include "pch.h"
#include <iostream>

// inline 키워드
// -> 이 함수 코드를 호출 시점에 복사해서 넣어주세오~
// -> 함수 호출 비용(오버헤드) -> 근데 기준은 컴파일러가 한다!
class CCalculator
{
public:
    inline void PrintFunc()
    {
        std::cout << "계산기 그리기!" << std::endl;
    }
protected:

private:
};

inline int Sub(int _Dest, int _Src)
{

    return _Dest - _Src;
}


int main()
{
    for (int x = 0; x < 10; ++x)
    {
        Sub(2, 1);
    }
}
