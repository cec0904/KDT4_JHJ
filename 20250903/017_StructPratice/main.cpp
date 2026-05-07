#include <Windows.h>
#include <iostream>

// 바이트 패딩에 대해서 공부하기

// 구조체의 크기는 사람이 생각하는 크기랑 다를 수 있다.
// 컴파일러가 효율적으로 메모리를 불러오기 위하여, 바이트패딩
// 선언시 크기가 큰 자료형부터 작은 자료형 순서대로 선언하면 좋다.

// 외우자!! 선언시 자료형 크기 순서대로 선언하는 것!!

typedef struct tagPID
{
	char m_strName[256];
	int iID;
	char strAddress[256];
}tPID, * ptPID;

int main()
{
	tPID ids[3];

	std::cout << sizeof(tPID) << std::endl;

	ZeroMemory(ids, sizeof(ids));

	for (int y = 0; y < 3; ++y)
	{
		std::cout << "이름을 입력하세요 :";
		std::cin >> ids[y].m_strName;

		std::cout << "주민번호를 입력하세요 : ";
		std::cin >> ids[y].iID;

		std::cout << "주소를 입력하세요 : ";
		std::cin >> ids[y].strAddress;
	}

	for (int y = 0; y < 3; ++y)
	{
		std::cout << ids[y].m_strName << std::endl;

		std::cout << ids[y].iID << std::endl;

		std::cout << ids[y].strAddress << std::endl;
	}

	return 0;
}