#include "pch.h"
#include "Cqueue.h"


int main()
{
    std::queue<int> stlQueue = {};
    //
    //stlQueue.push(10);
    //stlQueue.push(15);
    //stlQueue.push(35);
    //
    //// 맨 앞에 있는 거 뺌(사이즈는 그대로 값도 그대로 남아있는다.)
    //std::cout << stlQueue.front() << std::endl;
    //
    ////맨 뒤에 있는 거 뺌(사이즈는 그대로 값도 그대로 남아있는다.)
    //std::cout << stlQueue.back() << std::endl;
    //
    //stlQueue.pop();
    //
    //std::cout << stlQueue.front() << std::endl;


    JHJ::CQueue<int> A = {};

    JHJ::CQueue<int> B = {};

    A.push(10);
    A.push(3);
    A.push(1);
    std::cout << A.back() << std::endl;

    B.push(7);
    B.push(9);
    B.push(2);
    std::cout << B.back() << std::endl;

    // 스왑 구현 완료!
    A.swap(B);

    int a = 0;


    return 0;
}
