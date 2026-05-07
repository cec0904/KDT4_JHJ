#include <Windows.h>
#include <iostream>
#include <iomanip>
#define SIZE_MAX 256

typedef struct _tagStudent
{
	char m_strName[SIZE_MAX];
	int m_iStudnetNumber;
	int m_iKor;
	int m_iEng;
	int m_iMath;

	int m_iSum;
	float m_iAvg;

}STUDENT, *pSTUDENT;

STUDENT Get_Student_Info();
void	Set_Print_StudentInfo(const STUDENT& tStudentInfo);

int main()
{
	STUDENT tStudent;
	memset(&tStudent, 0, sizeof(tStudent));

	tStudent = Get_Student_Info();
	Set_Print_StudentInfo(tStudent);


	return 0;
}

STUDENT Get_Student_Info()
{
	STUDENT tTemp;

	memset(&tTemp, 0, sizeof(tTemp));

	std::cout << "이름을 입력하세요. " << std::endl;
	std::cin >> tTemp.m_strName;
	std::cout << std::endl;

	std::cout << "학번을 입력하세요. " << std::endl;
	std::cin >> tTemp.m_iStudnetNumber;
	std::cout << std::endl;

	std::cout << "국어를 입력하세요. " << std::endl;
	std::cin >> tTemp.m_iKor;
	std::cout << std::endl;

	std::cout << "영어를 입력하세요. " << std::endl;
	std::cin >> tTemp.m_iEng;
	std::cout << std::endl;

	std::cout << "수학을 입력하세요. " << std::endl;
	std::cin >> tTemp.m_iMath;
	std::cout << std::endl;

	tTemp.m_iSum = (tTemp.m_iKor + tTemp.m_iEng + tTemp.m_iMath);
	tTemp.m_iAvg = (static_cast<float>(tTemp.m_iSum) / 3.0f);

	return tTemp;
}

void Set_Print_StudentInfo(const STUDENT& tStudentInfo)
{
	system("cls");

	std::cout << "========================= 학생 정보 ========================" << std::endl;

	std::cout << "이름 : " << tStudentInfo.m_strName << std::endl;
	std::cout << "학번 : " << tStudentInfo.m_iStudnetNumber << std::endl;

	std::cout << "국어 : " << tStudentInfo.m_iKor << std::endl;
	std::cout << "영어 : " << tStudentInfo.m_iEng << std::endl;
	std::cout << "수학 : " << tStudentInfo.m_iMath << std::endl;

	std::cout << "총점 : " << tStudentInfo.m_iSum << std::endl;
	//std::cout << std::fixed << std::setprecision(2) << "평균 : " << tStudentInfo.m_iAvg << std::endl;
	printf_s("평균 : %.2f\n", tStudentInfo.m_iAvg);


	std::cout << std::endl;
	std::cout << std::endl;
}
