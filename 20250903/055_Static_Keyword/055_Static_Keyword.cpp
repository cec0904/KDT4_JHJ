#include "pch.h"
#include "CPrint.h"

// namespace를 통하여, 같은 이름의 함수라도, 이름공간을 통하여, 구분하여 실행할 수 있다.

namespace JHJ
{
    int g_Number = 0;

    void Func()
    {
        std::cout << "화요일!" << std::endl;
    }
}

void Func()
{
    std::cout << "너 대체 정체가 뭐야!" << std::endl;
}

enum class Week
{
    A,
    B,
    C,
    D,
    E
};

class G
{
public:
    static void B()
    {
        std::cout << "A" << std::endl;
    }
};



void Func(const int& _iValue)
{
    std::cout << _iValue << std::endl;
}


int main()
{
    Week::A;
    Week::B;
    G::B();
    JHJ::g_Number = 100;
    JHJ::Func();
    Func();
    Func(15);

    CPrint::myPrint();

    return 0;
}