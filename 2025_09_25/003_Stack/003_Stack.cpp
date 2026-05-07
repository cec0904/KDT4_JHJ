#include "pch.h"
#include "CStack.h"


int main()
{
    std::stack<INT> A = {};
    std::stack<INT> B = {};
    //std::cout << A.swap() << std::endl;
    //
    //std::cout << A.empty() << std::endl;

    B.push(10);
    B.push(20);
    // std::cout << B.top() << std::endl;
    B.pop();
    std::cout << B.empty() << std::endl;
  
    JHJ::CStack<INT> MyStack = {};
    JHJ::CStack<INT> MyStack2 = {};
    
    MyStack.push(10);
    MyStack.push(40);
    MyStack.push(25);

    MyStack2.push(5);
    MyStack2.push(2);
    MyStack2.push(1);
    
    // std::cout << MyStack.size() << std::endl;

    // std::cout << MyStack.empty() << std::endl;

    MyStack.swap(MyStack2);

    std::cout << MyStack.top() << std::endl;
    std::cout << MyStack.top() << std::endl;
    std::cout << MyStack.top() << std::endl;

    std::cout << MyStack2.top() << std::endl;
    std::cout << MyStack2.top() << std::endl;
    std::cout << MyStack2.top() << std::endl;

    std::cout << MyStack2.size() << std::endl;
    std::cout << MyStack.size() << std::endl;

    std::cout << MyStack.empty() << std::endl;
    std::cout << MyStack2.empty() << std::endl;

    int iArr[20] = {};

    int iLength = _countof(iArr);

    int C = 0;

    return 0;
}
