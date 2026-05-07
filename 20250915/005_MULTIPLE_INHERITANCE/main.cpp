#include <Windows.h>
#include <iostream>

/*
* 다중 상속
* -> 하나의 클래스가 두 개 이상의 부모 클래스로부터 동시에 속성과 기능을 물려받는 것을 말함.
*/

class People
{
public:
	People()
	{
		std::cout << "사람 생성자" << std::endl;
	}

	virtual ~People()
	{
		std::cout << "사람 소멸자" << std::endl;
	}
};

class Mom : public People
{
public:
	Mom(int _dna)
		: iMom_Dna(_dna)
	{
		std::cout << "엄마 생성자" << std::endl;
	}

	virtual ~Mom()
	{
		std::cout << "엄마 소멸자" << std::endl;
	}

protected:
	int iMom_Dna = 0;
};

class Dad : public People
{
public:
	Dad(int _dna)
		: iDad_Dna(_dna)
	{
		std::cout << "아버지 생성자" << std::endl;
	}

	virtual ~Dad()
	{
		std::cout << "아버지 소멸자" << std::endl;
	}

protected:
	int iDad_Dna = 0;
};

class Child : public Dad, public Mom
{
public:
	Child(int _dad, int _mom)
		: Mom(_mom)
		, Dad(_dad)
	{

	}

public:
	void myDna()
	{
		std::cout << iMom_Dna << iDad_Dna << std::endl;
	}
};

int main()
{
	Child* pChild = new Child(10, 20);

	pChild->myDna();

	return 0;
}