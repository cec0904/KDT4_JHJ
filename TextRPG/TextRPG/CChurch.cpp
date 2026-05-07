#include "pch.h"
#include "CChurch.h"

CChurch* CChurch::m_pInstance = nullptr;

CChurch::CChurch()
{

}

CChurch::~CChurch()
{

}

void CChurch::Create()
{
	assert(CChurch::m_pInstance == nullptr);

	CChurch::m_pInstance = new CChurch();

#pragma message("////////////////////////////////// CChurch Level 생성 완료.////////////////////////////////////////////")
}

CChurch* CChurch::Get()
{
	assert(CChurch::m_pInstance != nullptr);

	return CChurch::m_pInstance;
}

void CChurch::Delete()
{
	SAFE_DELETE(CChurch::m_pInstance);
}

void CChurch::PrintDesc()
{
	std::cout << "피가 만땅인디? 응~ 치료 안해줘!" << std::endl;
}