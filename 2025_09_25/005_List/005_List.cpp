#include "pch.h"
#include "CLinkedList.h"


int main()
{
    std::list<INT> lstMyList = {};
    // 
    // // 리스트 뒷 노드에 추가
    // lstMyList.push_back(10);
    // lstMyList.push_back(50);
    // std::cout << lstMyList.back() << std::endl;
    // 
    // // 리스트 앞 노드에 추가
    // lstMyList.push_front(30);
    // 
    // for (auto val : lstMyList)
    // {
    //     std::cout << val << " ";
    // }

    // std::cout << std::endl;
    // std::cout << std::endl;
    // 
    // // lstMyList.end()는 마지막 요소의 다음을 가리킨다. 절대 데이터가 아님.
    // for (auto iterBegin = lstMyList.begin(); iterBegin != lstMyList.end(); ++iterBegin)
    // {
    //     // 반복자가 가리키는 데이터에 접근하려면, "역참조 연산자"가 필요하다.
    //     std::cout << (*iterBegin) << " ";
    // }
    // 
    // /*
    // 역방향 반복자 : reverse_iterator
    // 뒤에서 부터 앞으로 반복하는 용도로 사용함.
    // */
    // 
    // std::cout << std::endl;
    // std::cout << std::endl;
    // 
    // auto reIter = lstMyList.rbegin();
    // auto reIterEnd = lstMyList.rend();
    // 
    // for (; reIter != reIterEnd; ++reIter)
    // {
    //     std::cout << (*reIter) << " ";
    // }
    // 
    // std::cout << std::endl;
    // std::cout << std::endl;
    // 
    // // const iter : 상수 반복자 - 값을 수정할 수 없는 반복자
    // auto constIter(lstMyList.cbegin());
    // auto constIterEnd(lstMyList.cend());
    // 
    // for (constIter; constIter != constIterEnd; ++constIter)
    // {
    //     std::cout << (*constIter) << " ";
    // }

    CLinkedList<int> A = {};

    A.push_back(10);
    A.push_back(20);
    A.push_front(30);
    A.push_front(50);

    std::cout << A.back() << std::endl;
    std::cout << A.front() << std::endl;


    std::cout << A.size() << std::endl;

    std::cout << A.empty() << std::endl;

    CLinkedList<int>::iter iter = A.begin();

    //auto iter = A.b

    return 0;
}
