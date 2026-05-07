#include "pch.h"
#include "CPerson.h"

void CPerson::PrintMyInfo()
{
	std::cout << "이름 : " << this->m_strName << std::endl;
	std::cout << "나이 : " << this->m_iAge << std::endl;
}
