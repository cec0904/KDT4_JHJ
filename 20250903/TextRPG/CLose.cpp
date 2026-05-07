#include "pch.h"
#include "CLose.h"

CLose* CLose::m_pInstance = nullptr;

void CLose::Create()
{
	assert(CLose::m_pInstance == nullptr);

	CLose::m_pInstance = new CLose();

#pragma message("////////////////////////////////// CLose Level 생성 완료.////////////////////////////////////////////")

}

CLose* CLose::Get()
{
	assert(CLose::m_pInstance != nullptr);

	return CLose::m_pInstance;
}

void CLose::Delete()
{
	SAFE_DELETE(CLose::m_pInstance);
}

CLose::CLose()
{

}

CLose::~CLose()
{

}