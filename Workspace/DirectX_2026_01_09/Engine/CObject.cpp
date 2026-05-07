#include "pch.h"
#include "CObject.h"

USINGNAMESPACE(Engine)

CObject::CObject()
{
	
}

CObject::~CObject()
{

}

void CObject::AddRef()
{
	++(this->m_RefCnt);
}

void CObject::Release()
{
	--(this->m_RefCnt);

	if (m_RefCnt == 0)
	{
		delete this;
	}
}

void CObject::Destroy()
{
	m_Active = FALSE;
}
