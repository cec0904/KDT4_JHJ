#include "pch.h"
#include "CMonsterCreate.h"

CMonsterCreate* CMonsterCreate::m_pInstance = nullptr;

CMonsterCreate::CMonsterCreate()
{

}

CMonsterCreate::~CMonsterCreate()
{

}

void CMonsterCreate::Create()
{
	assert(CMonsterCreate::m_pInstance == nullptr);

	CMonsterCreate::m_pInstance = new CMonsterCreate();
#pragma message("////////////////////////////////// CMonsterCreate Level 생성 완료.////////////////////////////////////////////")
}

CMonsterCreate* CMonsterCreate::Get()
{
	assert(CMonsterCreate::m_pInstance != nullptr);

	return CMonsterCreate::m_pInstance;
}

void CMonsterCreate::Delete()
{
	SAFE_DELETE(CMonsterCreate::m_pInstance);
}


