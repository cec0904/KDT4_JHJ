#include "pch.h"

typedef struct _tagLocation
{
    INT x = 0;
    INT y = 0;
    INT z = 0;
}sLocation;


class Animal
{
private:
    std::string m_Name = {};
};


int main()
{
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
    // std::string 은 문자만 받는 가변배열이면,
    // vector은 모든 자료형에 대응할 수  있는 가변 배열이다.
    // 배열은 중간데이터 삽입 삭제를 하면 효율이 않좋다.
    //std::vector<FLOAT> vecList = {};
    //std::vector<sLocation> vecList = {};
    //
    //std::vector<Animal> vecAnimal = {};
    //std::vector<Animal*> vecAnimal = {};

    std::vector<std::string> m_Jobs;

    // 1. 원소 데이터 추가하기
    m_Jobs.push_back("전사");
    m_Jobs.push_back("마법사");
    m_Jobs.push_back("궁수");
    m_Jobs.push_back("도적");

    int a = 0;

    // 데이터 가져오기도 배열이랑 같다.
   
    std::cout << m_Jobs[0] << std::endl;

    // 크기
    std::cout << "크기 : " << m_Jobs.size() << std::endl;

    // 사용량(안에 할당되어 있는 양
    std::cout << "캐파시티 : " << m_Jobs.capacity() << std::endl;

    // 첫번째 데이터 가져오기
    std::cout << "첫 번째 데이터 : " << m_Jobs.front() << std::endl;

    // 특정 인덱스 데이터 가져오기
    std::cout << "특정 인덱스 데이터 가져오기 : " << m_Jobs.at(2) << std::endl;

    // 범위기반 for문
    for (int i = 0; i < m_Jobs.size(); ++i)
    {
        std::cout << m_Jobs[i] << std::endl;
    }

    std::cout << std::endl;

    for (auto& Job : m_Jobs)
    {
        std::cout << Job << std::endl;
    }

    // 특정 요소 삭제
    m_Jobs.erase(m_Jobs.begin() + 1);

    // 모든 데이터 삭제
    m_Jobs.clear();

    int b = 0;

    /////////////////////////////////////////////////////////////////////
    ////////////////////////////////////////////////////////////////////
    std::vector<std::string> m_Tesks;

    /*
    * resize -> 배열의 길이를 () 매개변수 만큼 정해둔다.
    * reserve -> 배열의 메모리를 매개변수 만큼 예약해둔다.
    */

    m_Tesks.reserve(10);
    m_Tesks.resize(10);

    std::vector<int*> numbers;
    numbers.push_back(new int(1));
    numbers.push_back(new int(2));
    numbers.push_back(new int(3));
    numbers.push_back(new int(4));


    {
        for (auto& _ptr : numbers)
        {
            if (_ptr != nullptr)
            {
                delete _ptr;
                _ptr = nullptr;
            }
        }

        numbers.clear();
    }
    return 0;
}