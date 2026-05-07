#include "pch.h"


// 그렇다면 프로그램 실행 도중에 새롭게 할당하고 싶으면, 동적할당을 사용하면 된다.
   /*
   * 동적할당 : 런타임(프로그램 실행) 중 필요한 크기만큼 메모리를 힙 메모리 데이터 영역에 메모리를 할당하고 해제한다.
   *
   * C type
   *
   * 동적 할당 받는 함수
   * malloc() // 초기화 X
   * calloc() // 초기화 O
   *
   * 동적 할당 해제 함수
   * free()
   *
   * C++ type
   *
   * new
   * delete
   *
   */

int main()
{
    // 지역변수들은 컴파일 단계에서 메모리 크기가 정해진다.
    // 시작할 때 넣으려면 요거
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);

    int iNum = 0;
    int iBingo[256];

   // malloc
    // int 3개짜리 동적할당
    int* mArr = static_cast<int*>(malloc(sizeof(INT) * 3));
    // 동적할당이 실패하면 null이 나온다.
    
    if (mArr == NULL)
    {
        MessageBox(nullptr, TEXT("NULL"), TEXT("NULL"), MB_ICONERROR | MB_OK);
        assert(0);
    }

    for (int x = 0; x < 3; ++x)
    {
        mArr[x] = NULL;
    }

    mArr[0] = 10;
    mArr[1] = 20;
    mArr[2] = 30;

    std::cout << "malloc 결과 값" << std::endl;

    for (int x = 0; x < 3; ++x)
    {
        std::cout << mArr[x] << " ";
    }

    free(mArr);


    // 종료할 때 넣으려면 요거
    //_CrtDumpMemoryLeaks();

    return 0;
}
