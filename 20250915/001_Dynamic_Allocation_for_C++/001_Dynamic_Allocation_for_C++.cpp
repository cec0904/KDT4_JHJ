
#include "pch.h"
#pragma region MyRegion
/*
* C 타입 malloc, calloc
* 
* C++
* 생성 할당 => new
* 해제 => delete
* 
* malloc, calloc 이랑 가장 큰 차이점은
* 1가지 new랑 delelte는 생성자, 소멸자를 호출해준다.
*/
#pragma endregion


class CAnimal
{
public:
    std::string m_Name = {};
    int* HP;

public:
    // 기본 생성자
    CAnimal()
    {
        std::cout << "동물의 생성자" << std::endl;
        m_Name = "동물";
        HP = new int(1000);
    }

    // 매개변수가 있는 생성자
    // 변하지 않는 것은 const 레퍼런스 하는 것이 좋다.
    // 포인터나 레퍼런스(데이터를 아낄 수 있음)
    CAnimal(const std::string& _str)
    {
        std::cout << "매개변수 있는 생성자" << std::endl;
        m_Name = _str;
    }

    // 복사 생성자(근데 이러면 얇은 복사 아닌가?)
    // 얇은 복사(Shallow Copy) => 주소를 공유한다. 즉, 같은 곳을 가리키기 떄문에 참조 문제가 생긴다.
    // 실제 값만 복사하고 완전히 독립된 객체로 생성한다.

    // 이동 생성자
    // noexcept : 예외처리를 안하겠다고, 컴파일러에게 알려준다.
    CAnimal(CAnimal&& _Other) noexcept
    {
        m_Name = std::move(_Other.m_Name);
        HP = std::move(_Other.HP);
    }

    // 그래서 무조건 깊은 복사를 해야한다.
    CAnimal(const CAnimal& _Other)
    {
        this->m_Name = _Other.m_Name;
        this->HP = new int(*_Other.HP);
    }

    // 깊은 복사(Deep Copy)

    ~CAnimal()
    {
        std::cout << "동물의 소멸자" << std::endl;
        m_Name = "뼈";

        std::cout << m_Name << std::endl;
    }

private:
protected:
public:

};


int main()
{
    int* pNumber = new int(); // 데이터 초기화 x
    //int* pNumber = new int(1); // 1로 초기화함.
    *pNumber = 100;

    std::cout << *pNumber << std::endl;

    delete pNumber;
    pNumber = nullptr;

    // 배열 동적으로 할당받기
    char* pcArr = new char[100]();

    delete[] pcArr;
    pcArr = nullptr;

    //CAnimal animal;

    //CAnimal* pAnimal = (CAnimal*)malloc(sizeof(CAnimal)); // 생성자 호출이 없다.

    CAnimal* pAnimal = new CAnimal(); // 동적할당 했을 경우엔 
    // delete를 호출해야 소멸자가 호출됨
    delete pAnimal;

    CAnimal* pArrAnimal = new CAnimal[10];
    delete[] pArrAnimal;

    ////////////////////////////////////////////////////////////////////////////////
    CAnimal* pDog = new CAnimal();
    
    /////////////////////////////////이동 생성자/////////////////////////////////////
    CAnimal pDog3 = std::move(*pDog);
    delete pDog;
    pDog = nullptr;

    std::cout << pDog3.m_Name << std::endl;
    std::cout << (*pDog3.HP) << std::endl;
    return 0;
}