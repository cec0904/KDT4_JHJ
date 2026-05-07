#include "pch.h"

// 전역 변수 및 static(스태틱 정적변수)는 데이터 영역에 할당된다.
int iValue = 0;

// 함수는 스택 영역에 할당
int main()
{
    // 초기화를 하지 않으면, 쓰레기값이 할당된다.
    int arr[10];

    for (int iCount = 0; iCount < 10; ++iCount)
    {
        cout << arr[iCount] << " ";
    }

    std::cout << endl;

    // ZeroMemory : 윈도우 매크로, 메모리를 모두 0으로 밀어버린다.
    ZeroMemory(arr, sizeof(arr));

    int arrLength = (sizeof(arr) / sizeof(int));

    // 또는

    std::fill_n(arr, arrLength, 0);

    for (int iCount = 0; iCount < 10; ++iCount)
    {
        cout << arr[iCount] << " ";
    }
}