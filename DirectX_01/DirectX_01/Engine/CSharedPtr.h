#pragma once
#include "CObject.h"

BEGIN(Engine)
template <typename T>
class CSharedPtr
{
private:
	T* m_Obj = nullptr;

public:
	CSharedPtr()
	{

	}

	CSharedPtr(T* _Obj)
	{
		m_Obj = _Obj;

		if (m_Obj != nullptr)
		{
			m_Obj->AddRef();
		}
	}

	CSharedPtr(const CSharedPtr& _Ptr)
	{
		m_Obj = _Ptr.m_Obj;

		if (m_Obj != nullptr)
		{
			m_Obj->AddRef();
		}
	}
	CSharedPtr(CSharedPtr&& _Ptr) noexcept

	{
		m_Obj = _Ptr.m_Obj;

		if (m_Obj != nullptr)
		{
			m_Obj->AddRef();
		}
	}

	virtual ~CSharedPtr()
	{
		if (m_Obj != nullptr)
		{
			m_Obj->Release();
		}
	}

public:
	void operator =(T* _Obj)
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
	void operator =(const CSharedPtr& _Ptr)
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
	void operator =(CSharedPtr&& _Ptr)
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

	bool operator ==(T* _Obj) const
	{
		return m_Obj == _Obj;
	}

	bool operator ==(const CSharedPtr& _Ptr) const
	{
		return m_Obj == _Ptr.m_Obj;
	}

	bool operator ==(CSharedPtr&& _Ptr) const
	{
		return m_Obj == _Ptr.m_Obj;
	}

	bool operator !=(T* _Obj) const
	{
		return m_Obj != _Obj;
	}

	bool operator !=(const CSharedPtr& _Ptr) const
	{
		return m_Obj != _Ptr.m_Obj;
	}

	bool operator !=(CSharedPtr&& _Ptr) const
	{
		return m_Obj != _Ptr.m_Obj;
	}

	T* operator ->() const
	{
		return m_Obj;
	}


	T* Get() const
	{
		return m_Obj;
	}

	operator T* () const
	{
		return m_Obj;
	}

};
END

