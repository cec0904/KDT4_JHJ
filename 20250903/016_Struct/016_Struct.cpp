#include "pch.h"
#include <iostream>

#define LENGTH_SIZE 256

typedef struct tagSudentInfo
{
	char strStudentName[LENGTH_SIZE] = {};
	int iStudentNumbers = 0;
	int m_iKor = 0;
	int m_iEng = 0;
	int m_iMath = 0;
	int m_iSum = 0;
}tSTUDENT;

int main()
{
	tSTUDENT tStudent[3] = {};


	// 1. Input Logic
	for (int y = 0; y < 3; ++y)
	{
		std::cout << "[" << (y + 1) << "]" << "학생 이름을 입력하세요. :";
		std::cin >> tStudent[y].strStudentName;

		std::cout << "[" << (y + 1) << "]" << "학생 학번을 입력하세요. :";
		std::cin >> tStudent[y].iStudentNumbers;

		std::cout << "[" << (y + 1) << "]" << "국어 성적을 입력하세요. :";
		std::cin >> tStudent[y].m_iKor;

		std::cout << "[" << (y + 1) << "]" << "영어 성적을 입력하세요. :";
		std::cin >> tStudent[y].m_iEng;

		std::cout << "[" << (y + 1) << "]" << "수학 성적을 입력하세요. :";
		std::cin >> tStudent[y].m_iMath;

		tStudent[y].m_iSum = (tStudent[y].m_iKor + tStudent[y].m_iEng + tStudent[y].m_iMath);
	}


	// 개행
	std::cout << std::endl;
	std::cout << std::endl;

	// 2. OutPut Logic
	for (int y = 0; y < 3; ++y)
	{
		std::cout << "[" << (y + 1) << "]" << "학생 이름: ";
		std::cout << tStudent[y].strStudentName;

		std::cout << std::endl;

		std::cout << "[" << (y + 1) << "]" << "학생 번호: ";
		std::cout << tStudent[y].iStudentNumbers;
		std::cout << std::endl;

		std::cout << "[" << (y + 1) << "]" << "학생 국어 점수: ";
		std::cout << tStudent[y].m_iKor;
		std::cout << std::endl;

		std::cout << "[" << (y + 1) << "]" << "학생 영어 점수: ";
		std::cout << tStudent[y].m_iEng;
		std::cout << std::endl;

		std::cout << "[" << (y + 1) << "]" << "학생 수학 점수: ";
		std::cout << tStudent[y].m_iMath;
		std::cout << std::endl;

		std::cout << "[" << (y + 1) << "]" << "성적 합계: ";
		std::cout << tStudent[y].m_iSum;
		std::cout << std::endl;

		// 개행
		std::cout << std::endl;
	}

	return 0;
}
