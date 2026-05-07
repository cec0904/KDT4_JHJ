#include <Windows.h>
#include <iostream>
#include <string>

/*
* C++ 라이브러리 문자열
*/

std::string str = "Hello, World!";

int main()
{
	// 길이가 알고 싶다?

	std::cout << "문자열의 길이 : " << str.length() << std::endl;


	str.resize(1024);

	std::cout << "문자열의 크기 : "<< str.size() << std::endl;

	// - 문자열이 재할당 없이 저장할 수 있는 최대 문자 수를 의미합니다.
	std::cout << "문자열 사용량 : " << str.capacity() << std::endl;

	const char* chStr01 = str.c_str();

	const char* chStr02 = str.data();

	// 이문자열이 비어 있는가? 확인하는 것
	bool bIsEmpty = str.empty();
	// 비어있으면, true
	// 비어있지 않으면 false
	std::cout << "비어 있는지 확인 : " << bIsEmpty << std::endl;

	std::string StrTest01 = "Hello!";

	// 문자열을 '\0'으로 바꿔줌 즉 비어준다.
	StrTest01.clear();

	std::string strHello01 = "Hello!";
	std::string strHello02 = "Hello!";

	if (strHello01 == strHello02)
	{
		std::cout << "같습니다." << std::endl;
	}
	else
	{
		std::cout << "디르다." << std::endl;
	}

	std::string str[5] = {"고블린", "전사", "마법사", "궁수", "도적"};

	std::string strSerch = {};

	size_t Position = 0;

	std::cin >> strSerch;

	size_t findIndex = 0;

	for (int x = 0; x < 5; ++x)
	{
		findIndex = strSerch.find(str[x]);

		if (findIndex != std::string::npos)
		{
			std::cout << "찾은 인덱스 : " << x << "\t" << "찾은 문자열의 Postion : " 
				<< findIndex << std::endl;

			break;
		}
		else
		{
			std::cout << "없음" << std::endl;
			continue;
		}
	}

	

	

	

	return 0;
}
