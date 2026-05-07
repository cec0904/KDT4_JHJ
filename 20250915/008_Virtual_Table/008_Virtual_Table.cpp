#include "pch.h"
#include <functional>

class CBase
{
public:
    CBase()
    {
        std::cout << "CBase의 생성자" << std::endl;
    }

    virtual ~CBase()
    {
        std::cout << "CBase의 소멸자" << std::endl;
    }

    virtual void PrintFunc()
    {
        std::cout << "부모" << std::endl;
    }

    void Print()
    {
        std::cout << 'A' << std::endl;
    }

    void Print02(int A)
    {
        std::cout << 'B' << std::endl;
    }
};

int Add(const int _Dest, const int _Src)
{
    int iResult = _Dest + _Src;

    return iResult;
}

int Minus(const int _Dest, const int _Src)
{
    int iResult = _Dest - _Src;

    return iResult;
}

int Div(const int _Dest, const int _Src)
{
    int iResult = _Dest / _Src;

    return iResult;
}

int Mul(const int _Dest, const int _Src)
{
    int iResult = _Dest * _Src;

    return iResult;
}


class CDerived : public CBase
{
public:
    CDerived()
    {
        std::cout << "CDerived의 생성자" << std::endl;
    }

    virtual ~CDerived()
    {
        std::cout << "CDerived의 소멸자" << std::endl;
    }

    void PrintFunc() override
    {
        std::cout << "B" << std::endl;
    }

    int Add(const int _Dest, const int _Src)
    {
        return _Dest + _Src;
    }

    int Minus(const int _Dest, const int _Src)
    {
        return _Dest - _Src;
    }

    int Mul(const int _Dest, const int _Src)
    {
        return _Dest * _Src;
    }

    int Div(const int _Dest, const int _Src)
    {
        return _Dest / _Src;
    }
};

/////////////////////////////////////////////////////////////////
   ///함수 포인터////////////////////////////////////////////////////
   // 문법 -> 반환타입 (*변수이름)(매개변수 자료형 타입 목록) = 함수

void Func1()
{
    std::cout << "Func1" << std::endl;

    return;
}

void Func2(int A, int B)
{
    std::cout << "Func2" << std::endl;
}

int Func3(int A, float B, char C)
{
    std::cout << "Func3" << std::endl;

    return 10;
}

int main()
{
    CDerived* pCDerive = new CDerived();

    CBase* pBase = new CBase();
    
    CDerived CDerive;

    pCDerive->PrintFunc();
    
    // 포인터에 함수를 담고 싶어서..
    // 즉 함수도 주소를 가지고 있다.
    void (*FuncPtr1)(void) = Func1;

    void (*FuncPtr2)(int, int) = Func2;

    int (*FuncPtr3)(int, float, char) = Func3;

    FuncPtr1;

    FuncPtr2;
    FuncPtr3(20, 10, 'A');

    ///////////////////////////////////////////////////////////////////////
    void (CBase:: * pPrint)() = &CBase::Print;
    void (CBase:: * pPrint2)(int) = &CBase::Print02;

    (pBase->*pPrint)();
    (pBase->*pPrint2)(10);

    // 실습 함수 포인터 사칙연산 반환 값 있고,  매개변수로 숫자 2개

    int (*pAddFunc)(int, int) = Add;
    int (*pMinusFunc)(int, int) = Minus;
    int (*pDiv)(int, int) = Div;
    int (*pMul)(int, int) = Mul;

    std::cout << pAddFunc(20, 30) << std::endl;
    std::cout << pMinusFunc(50, 20) << std::endl;
    std::cout << pDiv(40, 2) << std::endl;
    std::cout << pMul(5, 5) << std::endl;


    std::cout << std::endl;
    std::cout << std::endl;


    int  (CDerived:: * ppAdd)(int , int) = &CDerived::Add;
    int  (CDerived:: * ppMinus)(int , int) = &CDerived::Minus;
    int  (CDerived:: * ppMul)(int , int) = &CDerived::Mul;
    int  (CDerived:: * ppDiv)(int , int) = &CDerived::Div;

    std::cout << (pCDerive->*ppAdd)(50, 20)    << std::endl;
    std::cout << (pCDerive->*ppMinus)(50, 20)  << std::endl;
    std::cout << (pCDerive->*ppMul)(50, 20)    << std::endl;
    std::cout << (pCDerive->*ppDiv)(50, 20)    << std::endl;
    
    return 0;
}