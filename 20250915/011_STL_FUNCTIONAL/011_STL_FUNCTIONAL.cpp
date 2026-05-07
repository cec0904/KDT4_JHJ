#include "pch.h"
#include <iostream>

// 다양한 종류의 함수를 하나의 타입으로 묶어주는 함수 포인터 타입
#include <functional>

#include <vector>

// std::function<반환타입(매개변수)> 변수명

void PrintFunction01()
{
    std::cout << "functional" << std::endl;
}

float PrintTwofloat(float _Dest, float _Src)
{
    std::cout << "functional" << std::endl;
    printf_s("%.2f \n", _Dest);
    printf_s("%.2f \n", _Src);

    return 3.14f;
}
// 클래스 멤버함수

class CCaculator
{
public:
    CCaculator() = default;
    virtual ~CCaculator() = default;

public:
    void Print()
    {
        std::cout << "계산기 만들기" << std::endl;
    }

    int Add(int _Dest, int _Src)
    {
        return _Dest + _Src;
    }

    float Sub(int _Dest, int _Src)
    {
        return static_cast<float>(_Dest) - static_cast<float>(_Src);
    }
};

int main()
{
#pragma region 일반함수
    // 매개변수, 반환 값이 void
    std::function<void(void)> pFunc01 = PrintFunction01;
    std::function<float(float, float)> pFunc02 = PrintTwofloat;

    pFunc01();
    pFunc02(5.0f, 10.0f);
#pragma endregion

#pragma region 클래스 멤버 함수
    CCaculator cal;

    // 멤버함수 std::function
    //int Add(int _Dest, int _Src)

    std::function<int(int, int)> pFunc03;

    // 순서를 잘 넣어줘야함. 순서를 이상하게 넣으면, 다른 값이 매개변수 안으로 들어올 수 있다.
    pFunc03 = std::bind(&CCaculator::Add, &cal, std::placeholders::_1, std::placeholders::_2);

    std::cout << pFunc03(20, 30) << std::endl;

    std::function<void(void)> pPrint;
    pPrint = std::bind(&CCaculator::Print, &cal);

    pPrint();

    std::function<float(int, int)>pSubFunction;
    pSubFunction = std::bind(&CCaculator::Sub, &cal, std::placeholders::_1, std::placeholders::_2);

    printf_s("%.2f\n", pSubFunction(20, 10));

#pragma endregion

    std::vector< std::function<float(int, int)>> vec;

    vec.push_back(pSubFunction);

    //std::cout << vec[0](30.0f, 20.0f) << std::endl;
    printf_s("%.2f\n", vec.back()(30, 20));


    return 0;
}
