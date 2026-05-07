#include <iostream>
#pragma region MyRegion

//dynamic_cast 

//static_cast

// 이거 2개를 MSDN으로 함 보자!

#pragma endregion

class Parent
{
public:
	Parent() = default;
	virtual ~Parent() = default;


};

class Derived : public Parent
{
public:
	Derived() = default;
	virtual ~Derived() = default;
};

int main()
{
	Derived* cDerived = new Derived();

	// 안전한 업 캐스팅
	Parent* pParent = static_cast<Derived*>(cDerived);

	Derived* pTemp = nullptr;

	if ((pTemp = dynamic_cast<Derived*>(pParent)) == nullptr)
	{
		std::cout << "null이야!" << std::endl;
	}
	else
	{
		std::cout << "null아님" << std::endl;
	}

	float fPi = 0.5f;

	int iNumber = static_cast<int>(fPi);

	std::cout << iNumber << std::endl;



	return 0;
}


