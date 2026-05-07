#include "pch.h"

//컴파일러야 다른 파일에 애 있으니까 일단 있다고 하자.
extern int g_iNumber; // 초기화는 여기에서 하는 것이 아님 // 가져온다고 선언만 하는 것이다.
extern void Set_NumberPrint();

int main()
{
    std::cout << "Hello World!\n";
    std::cout << g_iNumber << std::endl;

    Set_NumberPrint();

    return 0;
}
