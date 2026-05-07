#include "pch.h"
#include <iostream>

#pragma region 메모
// 빈 클래스 sizeof() 1바이트
// 그리고 빈 클래스에서 함수 호출하면, 일단 컴파일러는 접근해서, 일단 함수를 호출 해본다. 일단 함수는 코드영역에 있으니까. 호출이 된다. 즉 별개인 것이다.
// 하지만 함수 안에 멤버함수를  수정하면, 바로 즉시 크래쉬
#pragma endregion

#pragma region 순수가상함수

// 강제로 하위 클래스에 오버라이드 할 수 있게 해주는 함수!

#pragma endregion

class Animal
{
	
public:
	Animal() = default;
	virtual ~Animal() = default;

public:
	virtual void Move() PURE;
};

class CDog : public Animal
{
public:
	CDog() = default;
	~CDog() = default;

public:
	// Animal을(를) 통해 상속됨
	void Move() override
	{
		std::cout << "강아지 무브" << std::endl;
	}
};

int main()
{
   
}

