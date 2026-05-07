#include "pch.h"
#include "CObject.h"

USINGNAMESPACE(Engine)

CSharedPtr::CSharedPtr()
{

}

CSharedPtr::CSharedPtr(CObject* _Obj)
{
	m_Obj = _Obj;

	if (m_Obj != nullptr)
	{
		m_Obj->AddRef();
	}
}

CSharedPtr::CSharedPtr(const CSharedPtr& _Ptr)
{
	m_Obj = _Ptr.m_Obj;

	if (m_Obj != nullptr)
	{
		m_Obj->AddRef();
	}
}

CSharedPtr::CSharedPtr(CSharedPtr&& _Ptr)
{
	m_Obj = _Ptr.m_Obj;

	if (m_Obj != nullptr)
	{
		m_Obj->AddRef();
	}
}

CSharedPtr::~CSharedPtr()
{
	if (m_Obj != nullptr)
	{
		m_Obj->Release();
	}
}

void CSharedPtr::operator=(CObject* _Obj)
{
	if (m_Obj != nullptr)
	{
		m_Obj->Release();
	}

	m_Obj = _Obj;

	// 오브젝트가 있을 경우 참조가 일어나는 것이기 때문에 참조 카운트 1 증가
	if (m_Obj)
	{
		m_Obj->AddRef();
	}

}

void CSharedPtr::operator=(const CSharedPtr& _Ptr)
{
	if (m_Obj != nullptr)
	{
		m_Obj->Release();
	}

	m_Obj = _Ptr.m_Obj;

	// 오브젝트가 있을 경우 참조가 일어나는 것이기 때문에 참조 카운트 1 증가
	if (m_Obj)
	{
		m_Obj->AddRef();
	}
}

void CSharedPtr::operator=(CSharedPtr&& _Ptr) 
{
	if (m_Obj != nullptr)
	{
		m_Obj->Release();
	}

	m_Obj = _Ptr.m_Obj;

	// 오브젝트가 있을 경우 참조가 일어나는 것이기 때문에 참조 카운트 1 증가
	if (m_Obj)
	{
		m_Obj->AddRef();
	}
}

bool CSharedPtr::operator==(CObject* _Obj) const
{
	return m_Obj == _Obj;
}

bool CSharedPtr::operator==(const CSharedPtr& _Ptr) const
{
	
	return m_Obj == _Ptr.m_Obj;
}

bool CSharedPtr::operator==(CSharedPtr&& _Ptr) const
{
	return m_Obj == _Ptr.m_Obj;
}

bool CSharedPtr::operator!=(CObject* _Obj) const
{
	return m_Obj != _Obj;
}

bool CSharedPtr::operator!=(const CSharedPtr& _Ptr) const
{
	return m_Obj != _Ptr.m_Obj;
}

bool CSharedPtr::operator!=(CSharedPtr&& _Ptr) const
{
	return m_Obj != _Ptr.m_Obj;
}

CObject* CSharedPtr::operator->() const
{
	return m_Obj;
}

CObject* CSharedPtr::Get() const
{
	return m_Obj;
}

CSharedPtr::operator CObject* () const
{
	return m_Obj;
}