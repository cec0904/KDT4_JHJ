#include "pch.h"
#include <vector>
#include "CVector.h"



/*
*   가변 배열
*   런타임(프로그램 실행) 중에 할당된 배열로 메모리 크기가 런타임 도중에 변환될 수 있다.
* 
*   기존에 메모리 공간이 가능차면 새로운 매모리를 할당 하고 기존에
*   메모리의 데이터를 새로운 메모리에 복사한 후에 기존의 메모리는 해제한다.
*   -   한번 생각해서 malloc을 이용해서 만들어보자! (오타 있을 수 있으므로 교정)
*   -   init() -> 배열 초기화
*   -   PushBack -> 데이터 순서대로 넣기
*   -   sort -> 정렬
*   -   Reallocate() -> 재할당
*   -   size() -> 사이즈
*   -   Capacity -> 사용량
*/

int main()
{
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);

    //// malloc은 void*를 반환하기 때문에 casting을 해줘야한다.
    //int* _ptr = (int*)malloc(sizeof(int) * 3);
    //
    //if (_ptr == nullptr)
    //{
    //    assert(0);
    //}

    //// _mssize : 이 매크로는 포인터에 동적할당된 크기를 바이트로 알려준다 예) 4바이트 * 3개 = 12Byte
    //size_t szSize = (_msize(_ptr) / sizeof(int));

    //std::cout << szSize << std::endl;

   /* _ptr[0] = 10;
    _ptr[1] = 20;
    _ptr[2] = 30;*/

    JUNG::CVector m_arr;


    m_arr.push_back(10);
    m_arr.push_back(50);
    m_arr.push_back(20);

    m_arr.Sort();

    size_t Size;




  /*  std::cout << m_arr.Size() << std::endl;
    
    std::cout << m_arr.back() << std::endl;
    std::cout << m_arr.back() << std::endl;

    std::cout << m_arr.Size() << std::endl;

    std::cout << m_arr.Capacity() << std::endl;*/

    // 이렇게도 사용가능하다.
    Size = m_arr;

    for (size_t i = 0; i < Size; i++)
    {
        std::cout << m_arr[i] << std::endl;
    }

   /* std::vector<int> a;

    a.push_back(10);

    std::cout << a.back() << std::endl;*/


    //SAFE_DELETE(_ptr);

    size_t mA =  m_arr.Capacity();

    //int a = 0;

    return 0;
}
