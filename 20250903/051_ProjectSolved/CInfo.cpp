#include "pch.h"
#include "CInfo.h"

CInfo::CInfo(std::string _strName, UINT _iId, UINT _iKor, UINT _iEng, UINT _iMath)
{
	{
		m_strName = _strName;
		m_iId = _iId;
		m_iKor = _iKor;
		m_iEng = _iEng;
		m_iMath = _iMath;


		m_iSum = (m_iKor + m_iEng + m_iMath);
		m_fAvg = (m_iSum / 3.0f);
	}
}

void CInfo::Print_StudentInfo()
{
	std::cout << "=======================[INFO]======================" << std::endl;
	std::cout << std::endl;
	std::cout << std::endl;

	std::cout << "이름 : " << m_strName << std::endl;
	std::cout << "학번 : " << m_iId << std::endl;
	std::cout << std::endl;

	std::cout << "국어 : " << m_iKor << std::endl;
	std::cout << "영어 : " << m_iEng << std::endl;
	std::cout << "수학 : " << m_iMath << std::endl;
	std::cout << std::endl;

	std::cout << "총점 : " << m_iSum << std::endl;
	printf_s("평균 : %.2f\n", m_fAvg);
	
	std::cout << std::endl;
	std::cout << std::endl;

}

void CInfo::ReCaculate()
{
	m_iSum = (m_iKor + m_iEng + m_iMath);
	m_fAvg = (m_iSum / 3.0f);
}
