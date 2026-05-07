#pragma once

typedef struct _tagINFO_DESC
{
	std::string		m_strName = {};
	UINT	m_iAge = 0;
	UINT	m_StudentNumber = 0;
	UINT	m_iKor = 0;
	UINT	m_iEng = 0;
	UINT	m_iMath = 0;

	UINT	m_Sum = 0;
	FLOAT	m_Avg = 0;



}INFO_DESC;

class CInfo
{
public:
	CInfo();
	virtual ~CInfo();

public:
	void SetInfoDesc()
	{
		std::cout << "이름 : ";
		std::cin >> m_InfoDesc.m_strName;

		std::cout << "학번 : ";
		std::cin >> m_InfoDesc.m_StudentNumber;

		std::cout << "나이 : ";
		std::cin >> m_InfoDesc.m_iAge;
		
		std::cout << "국어 : ";
		std::cin >> m_InfoDesc.m_iKor;

		std::cout << "영어 : ";
		std::cin >> m_InfoDesc.m_iEng;

		std::cout << "수학 : ";
		std::cin >> m_InfoDesc.m_iMath;

		m_InfoDesc.m_Sum = (m_InfoDesc.m_iKor + m_InfoDesc.m_iEng + m_InfoDesc.m_iMath);
		m_InfoDesc.m_Avg = (m_InfoDesc.m_Sum / 3.0f);

	}

	INFO_DESC& GetInfoDesc()
	{
		return m_InfoDesc;
	}

	void Print_Info()
	{
		std::cout << "==================[내 정보]==================" << std::endl;

		std::cout << GetInfoDesc().m_strName << std::endl;
		std::cout << GetInfoDesc().m_iAge << std::endl;
		std::cout << GetInfoDesc().m_StudentNumber << std::endl;
		std::cout << GetInfoDesc().m_iKor << std::endl;
		std::cout << GetInfoDesc().m_iEng << std::endl;
		std::cout << GetInfoDesc().m_iMath << std::endl;

		std::cout << GetInfoDesc().m_Sum << std::endl;
		std::cout << GetInfoDesc().m_Avg << std::endl;

		std::cout << std::endl;
		std::cout << std::endl;
	}

protected:

private:
	INFO_DESC	m_InfoDesc = {};
	

};

