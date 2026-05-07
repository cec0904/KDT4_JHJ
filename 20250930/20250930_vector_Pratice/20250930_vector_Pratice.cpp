// 20250930_vector_Pratice.cpp : 이 파일에는 'main' 함수가 포함됩니다. 거기서 프로그램 실행이 시작되고 종료됩니다.
//

#include "pch.h"
#include "CMyVector.h"
#include <vector>


int main()
{
    JHJ::CMyVector<int> A = {};


    A.push_back(10);
    A.pop_back();

    std::vector<int> B = {};


    B.push_back(10);
    std::cout << B.back() << std::endl;


    int a = 0;

    return 0;
}
