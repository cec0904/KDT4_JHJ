#include "CSingleton.h"

CSingleton* CSingleton::m_pInstance = nullptr;

void CSingleton::Create()
{
	// 이미 생성된 인스턴스가 없어야 함
	assert(CSingleton::m_pInstance == nullptr);

	m_pInstance = new CSingleton();
}

CSingleton* CSingleton::Get()
{
	// 객체가 생성되어 있어야 함
	assert(CSingleton::m_pInstance != nullptr);

	return m_pInstance;
}

void CSingleton::Delete()
{
	if (CSingleton::m_pInstance != nullptr)
	{
		delete m_pInstance;
		m_pInstance = nullptr;
	}
}

