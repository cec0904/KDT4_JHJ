#include <Windows.h>
#include <iostream>
#include <iomanip>

#define LENGTH_MAX 256
using namespace std;

// 함수 프로토타입 선언

typedef struct _tagStudent
{
	char m_strName[LENGTH_MAX];
	int	m_iStudentNumber;

	int m_iKor;
	int m_iEng;
	int m_iMath;
	
	int m_Sum;
	float m_fAvg;
}tStudent, *ptStudent;



tStudent SetStudentInfo();
void Print_StudentInfo(const tStudent& _tStudentInfo);

int main()
{
	tStudent tStudent;
	ZeroMemory(&tStudent, sizeof(tStudent));

	tStudent = SetStudentInfo();

	Print_StudentInfo(tStudent);


	return 0;
}

tStudent SetStudentInfo()
{
	tStudent tTemp;
	ZeroMemory(&tTemp, sizeof(tTemp));

	std::cout << "이름을 입력해주세요. >> ";
	std::cin >> tTemp.m_strName;

	std::cout << "학번을 입력해주세요. >> ";
	std::cin >> tTemp.m_iStudentNumber;

	std::cout << "국어 점수를 입력해주세요. >> ";
	std::cin >> tTemp.m_iKor;

	std::cout << "영어 점수를 입력해주세요. >> ";
	std::cin >> tTemp.m_iEng;

	std::cout << "수학 점수를 입력해주세요. >> ";
	std::cin >> tTemp.m_iMath;

	tTemp.m_Sum = (tTemp.m_iKor + tTemp.m_iEng + tTemp.m_iMath);
	tTemp.m_fAvg = ((tTemp.m_iKor + tTemp.m_iEng + tTemp.m_iMath) / 3.0f);


	return tTemp;
}

void Print_StudentInfo(const tStudent& _tStudentInfo)
{
	system("cls");

	std::cout << std::endl;

	std::cout << "==================================== 학생 정보 ====================================" << std::endl;

	std::cout << "이름 : " << _tStudentInfo.m_strName << std::endl;
	std::cout << std::endl;

	std::cout << "학번 : " << _tStudentInfo.m_iStudentNumber << std::endl;
	std::cout << std::endl;

	std::cout << "국어 : " << _tStudentInfo.m_iKor << std::endl;
	std::cout << std::endl;

	std::cout << "영어 : " << _tStudentInfo.m_iEng << std::endl;
	std::cout << std::endl;

	std::cout << "수학 : " << _tStudentInfo.m_iMath << std::endl;
	std::cout << std::endl;

	std::cout << "총점 : " << _tStudentInfo.m_Sum << std::endl;
	std::cout << std::endl;

	std::cout << std::fixed << std::setprecision(2) << "평균 : " << _tStudentInfo.m_fAvg << std::endl;
}
