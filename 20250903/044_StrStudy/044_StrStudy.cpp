#include "pch.h"

char str[] = "Hello World!";

char strDest[256] = "\0";
char strSrc[256] = " World!";

/*
	문자열을 조작할수 있는 여러 함수들을 사용할 것이다.

	문자열의
	- 길이
	- 복사
	- 문자열 이어붙이기
	- 비교
	- 문자열 나누기
*/

/*
	리터럴 문자열
	-> 코드 내에서 직접 표현되는 문자열 상수 이다.
	보통 " "큰따오표 로 작성된다.

	메무리 구조중 데이터 영역 그중에서도 읽기 전용 메모리영역에 주소가 할당된다.

	같은 문자열이면 하나의 주소를 가지고 가져다 사용한다.

	맨뒤에 자동으로 \0 널 문자가 들어간다.
*/

int main()
{
#pragma region strlen
	std::cout << "문자열 길이 : " << static_cast<int>(strlen(str)) << std::endl;
#pragma endregion

#pragma region 리터럴 문자
	int array[] = { 1,2,3,4 };
	char str[] = "Hello, World";	//문자열 선언 및 초기화 방법 1
	char str2[20] = "";				//문자열 선언 및 초기화 방법 2
#pragma endregion

#pragma region strcpy_s

	// 추가 팁 : 오류가 나왔을 떄는 중단이 아닌 다시하기로 어디서 터졌는 지 확인

	/*
		문자열을 복사한다.
		strcpy_s(복사할 목적지, 복사할곳 크기, 복사할 곳)
		strcpy는 옛날거라서 사용할려면 _CRT_SECURE_NO_WARNINGS 를 매크로로 정의해줘야하 한다.

		주의사항
		1. 복사할 곳이 충분히 크지 않으면, 메모리 침범이 일어날 수 있다.
		2. 복사할 곳이 \0(널 문자)로 끝나지 않으면 이상한 결과가 나올수도있다.

	*/
	// strcpy_s(|목적지|사이즈|출발지|
	// strcpy_s(dest, size, src)
	strcpy_s(strDest, strSrc);

	std::cout << strDest << std::endl;

#pragma endregion

#pragma region strcmp

	"Hello World!" == "Hello World!"; // 리터럴 문자열끼리 이렇게 비교하면, 주소를 비교하는 것.

	char str01[256] = "ABC";
	char str02[256] = "ABCD";

	if ((!strcmp(str01, str02)) == true)
	{
		std::cout << "같음" << std::endl;
	}
	else
	{
		std::cout << "다름" << std::endl;
	}

#pragma endregion

#pragma region 나누기(토큰)
	//	strtok_s(문자열, 구분자, 컨텍스트);
	//	문자열에서 구분자 기준으로 나누고 남은 문자열 이다.

	char str3[] = "A,B,C,D,E,F,G";
	char* pContext = nullptr;

	char* token = strtok_s(str3, ",", &pContext);

	while (token != nullptr)
	{
		std::cout << token << std::endl;
		std::cout << pContext << std::endl;
		token = strtok_s(nullptr, ",", &pContext);
	}
#pragma endregion

   
	strcpy_s(str3, "A, B;C:D F");
	pContext;

	char* token = strtok_s(str3, ",", &pContext);

	while (token != nullptr)
	{
		std::cout << token << std::endl;
		std::cout << pContext << std::endl;
		token = strtok_s(nullptr, ",;:", &pContext);
	}

}
