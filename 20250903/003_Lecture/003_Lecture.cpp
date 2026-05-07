#include "pch.h"
#pragma message("==== Array Build... ====")

// 하나의 데이터 공간만 생긴다.
int iNumber = 0;




int main()
{
#pragma region Array
    // 방법 1
    //int iNumbers[10] = {};


    // 방법 2
    //int iNumbers[10] = { 0, };

    int iNumbers[10];
    ZeroMemory(iNumbers, sizeof(iNumbers));

    {
        int iNumber = 2; // 최초 값을 넣어주면 초기화
    }

    {
       /** 같은 자료형으로 선언된 연속된 메모리 공간을 가지는 변수(자료구조)*/
      

       int ArrByte = sizeof(iNumbers);
       int iVarByte = sizeof(iNumbers[0]);

       UINT iLengthSize = (ArrByte / iVarByte);

       for (int x = 0; x < iLengthSize; ++x)
       {
           iNumbers[x] += (x + 1);

           cout << "[" << x << "] " << iNumbers[x] <<  endl;
       }

       ////////////////////////////////////////////////////////////
       char m_strName[32] = { 'H', 'E', 'L', 'L', 'O', '\0'};
       char strHello[32] = "Hello World!";

       ZeroMemory(strHello, sizeof(strHello));
      
       cout << strHello << endl;
       cout << m_strName << endl;

       ZeroMemory(m_strName, sizeof(m_strName));
      
       cout << m_strName << endl;

       strcpy_s(m_strName, sizeof(m_strName), "마법사");

       cout << m_strName << endl;

       int a = 0;

    }

 

#pragma endregion

    return 0;
}

#pragma message("==== Array Build Complete! ====")

