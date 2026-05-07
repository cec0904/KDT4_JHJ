#include <Windows.h>
#include <iostream>

#include <random>
#include <ctime>
//	별칭이름 | type
//	using UINT = unsigned int;

// 변수들은 전역변수로..
typedef struct _tagGameValues
{
	int iPlayerSelectNumber = 0;
	int iRandomNumber = 0;
	int iTriCount = 0;
	bool bIsGameLoop = false;

} tGameValue, *ptGameValue;

tGameValue tGameValues = {};



// 랜덤 숫자 받기
void Ready_Setting_RandomValue()
{
	tGameValues.iRandomNumber = (rand() % 100 + 1); // 1 ~ 100 사이에 숫자를 생성할 것
}

// 함수화...
bool Ready_Init()
{
	srand((UINT)time(NULL));

	tGameValues.bIsGameLoop = true;
	Ready_Setting_RandomValue();

	return true;
}

// 입력 받기
bool Ready_Input()
{
	std::cout << "==================Up & Down==================" << std::endl;
	std::cout << "시도한 횟수 : " << tGameValues.iTriCount << std::endl;
	std::cout << std::endl;

	std::cout << "1 부터 100까지의 숫자를 맞춰보세요(-99 : 게임종료) : ";
	std::cin >> tGameValues.iPlayerSelectNumber;

	if (std::cin.fail() == true)
	{
		std::cin.clear();
		std::cin.ignore(INT_MAX, '\n');

		return false;
	}
	else if (tGameValues.iPlayerSelectNumber == -99)
	{
		std::cout << "게임을 종료합니다." << std::endl;
		system("pause");
		tGameValues.bIsGameLoop = false;

		exit(0);
	}
	else if (tGameValues.iPlayerSelectNumber <= 0 || tGameValues.iPlayerSelectNumber > 100)
	{
		std::cout << "1 ~ 100 사이의 숫자를 입력하십시오" << std::endl;
		system("pause");

		return false;
	}

	return true;
}

// 업다운 체크 로직
bool Ready_Check()
{
	if (tGameValues.iPlayerSelectNumber > tGameValues.iRandomNumber)
	{
		// Down!
		std::cout << "Down! 입니다." << std::endl;
		++tGameValues.iTriCount;
		system("pause");

		return false;
	}
	else if (tGameValues.iPlayerSelectNumber < tGameValues.iRandomNumber)
	{
		// UP!
		std::cout << "Up! 입니다." << std::endl;
		++tGameValues.iTriCount;
		system("pause");

		return false;
	}
	else
	{
		// Correct!
		std::cout << "정답입니다!" << "\t" << "내가 입력한 답 : " << tGameValues.iPlayerSelectNumber << "\t" << "정답 : "
			<< tGameValues.iRandomNumber << std::endl;

		return true;
	}
}

void CMainGame()
{
	if ((!Ready_Init()) == true)
	{
		MessageBox(NULL, TEXT("초기화 실패!"), TEXT("초기화 실패!"), MB_ICONERROR | MB_OK);
		__debugbreak();
	}

	while (tGameValues.bIsGameLoop == true)
	{
		system("cls");
		if ((!Ready_Input()) == true)
		{
			continue;
		}

		if (Ready_Check() == true)
		{
			return;
		}
	}
}

int main()
{
	CMainGame();
	
	return 0;
}


