#include "pch.h"

#pragma region 상속
//상속이란?
//기존 클래스의 속성과 기능을 새로운 클래스가 물려받는 형태다.
//객체지향 프로그램의 핵심이다.

//키워드 공부
//절차지향 - 객체지향
//객체지향 -> 다형성
//절차지향 : 위에서 한 줄씩 내려가는 것.
//객체지향 : 프로그램 실행하면서 객체들의 기능 호출, 동작 -> 계속 동적으로 호출되는 것 즉, 객체들끼리 서로 동적으로 상호작용하고,
//솔리드


//virtual 키워드 
// -> 함수를 가상함수로 만들어준다.
// -> 가삼함수는 부모 클래스에서 함수를 호출해도 자식클래스로 만들어졌으면
// -> 자식 클래스에서 정의된 함수를 호출해준다.
// -> virtual 키워드를 이용하면 "가상함수 테이블"
// -> 인터페이스를 제공함으로써 어떤 기능을 만들 수 있는 지 제공해준다.

//다형성
//-> 동일한 함수 (연산자 등) 여러 데이터 타입 또는 객체에 대해 다양한 방식으로 동작한다.
//-> 함수 오버라이딩...(키워드)
//-> 유연성, 확장성이 매우 좋아진다.
#pragma endregion
class CParentAnimal
{
public:
    CParentAnimal() = default;
    virtual ~CParentAnimal() = default;

public:
    // virtual 키워드를 사용하면 부모의 함수를 자식에게 허용해준다.
    virtual void HowLing()
    {
        std::cout << "동물의 울음소리" << std::endl;
    }
protected:
    std::string m_Name;
private:
    
public:
    CParentAnimal(const std::string& m_Name)
        : m_Name(m_Name)
    {

    }
};

class CDog final : public CParentAnimal
{

public:
    CDog() = default;
    virtual ~CDog() = default;

public:
    std::string& GetName()
    {
        m_Name = "강아지";

        return m_Name;
    }
    // 부모의 함수를 재정의 하는 것은
    // 오버라이딩이라고 한다.
    void HowLing()
    {
        std::cout << "멍멍" << std::endl;
        __super::HowLing();
    }
protected:

private:
};

class CCat final : public CParentAnimal
{

public:
    CCat() = default;
    virtual ~CCat() = default;

public:
    void HowLing()
    {
        std::cout << "냠냠" << std::endl;
    }
};


int main()
{
  // 자식 클래스는 부모 클래스를 포인터로 들 수 있다.
    CParentAnimal* pDog = new CDog; // 업 캐스팅

    pDog->HowLing();

    CParentAnimal* pCat = new CCat;

    pCat->HowLing();

    std::vector<CParentAnimal*> mAnimals;
    mAnimals.emplace_back(new CDog);
    mAnimals.emplace_back(new CCat);
    mAnimals.emplace_back(new CDog);

    for (auto& animal : mAnimals)
    {
        animal->HowLing();
    }

    return 0;
}
