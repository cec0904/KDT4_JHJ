#pragma once
#include "Define.h"
#include "Function.h"

BEGIN(JHJ)

template <typename T>
class CStack
{
public:
	CStack();
	virtual ~CStack();

public:
	void push(const T& _Val);
	const size_t& top();
	void pop();
	size_t size();
	bool empty() const;
	void swap(JHJ::CStack<T>& _Right);

private:
	void Release();

private:
	T*	m_Ptr;
	INT m_Size;
	INT m_Top;

public:
	// 연산자도 사용자 정의가 가능하다.
	// 키워드는 operator 라는 키워드를 사용할 수 있다.
	T& operator[](size_t _iIndex)
	{
		return m_Ptr[_iIndex];
	}

protected:
};

template<typename T>
inline CStack<T>::CStack()
	: m_Ptr(nullptr)
	, m_Size(0)
	, m_Top(0)
{

}

template<typename T>
inline CStack<T>::~CStack()
{

}

template<typename T>
inline void CStack<T>::push(const T& _Val)
{
	++m_Size;

	if (m_Size == 1)
	{
		m_Ptr = new T[m_Size]();
	}

	auto* NewBuffer = new T[m_Size]();

	if (m_Ptr != nullptr)
	{
		for (size_t x = 0; x < m_Size; ++x)
		{
			NewBuffer[x] = m_Ptr[x];
		}

		SAFE_DELETE_ARRAY(m_Ptr);
	}

	//복사
	m_Ptr = NewBuffer;

	SAFE_NULL(NewBuffer);

	m_Ptr[(m_Size - 1)] = _Val;

	m_Top = m_Size;
}

template<typename T>
inline const size_t& CStack<T>::top()
{
	if (m_Size == 0)
	{
		ERR_MSG_BOX("SIZE가 0이라서 TOP 할 수가 없습니다. push()를 먼저 하시오.")
	}
	else
	{
		size_t iResult = m_Ptr[(m_Top - 1)];

		--m_Size;

		auto* NewBuffer = new T[m_Size]();

		if (m_Ptr != nullptr)
		{
			for (size_t x = 0; x < m_Size; ++x)
			{
				NewBuffer[x] = m_Ptr[x];
			}

			SAFE_DELETE_ARRAY(m_Ptr);
		}

		//복사
		m_Ptr = NewBuffer;

		SAFE_NULL(NewBuffer);

		m_Top = m_Size;

		return iResult;
	}
}

template<typename T>
inline void CStack<T>::pop()
{
	if (m_Size == 0)
	{
		ERR_MSG_BOX("SIZE가 0이라서 TOP 할 수가 없습니다. push()를 먼저 하시오.")
	}
	else
	{
		--m_Size;

		auto* NewBuffer = new T[m_Size]();

		if (m_Ptr != nullptr)
		{
			for (size_t x = 0; x < m_Size; ++x)
			{
				NewBuffer[x] = m_Ptr[x];
			}

			SAFE_DELETE_ARRAY(m_Ptr);
		}

		//복사
		m_Ptr = NewBuffer;

		SAFE_NULL(NewBuffer);

		m_Top = m_Size;
	}
}

template<typename T>
inline size_t CStack<T>::size()
{
	if (m_Size == 0)
	{
		return 0;
	}
	else
	{
		return m_Size;
	}
}

template<typename T>
inline bool CStack<T>::empty() const
{
	if (m_Size == 0)
	{
		return true;
	}
	else
	{
		return false;
	}
}

template<typename T>
inline void CStack<T>::swap(JHJ::CStack<T>& _Right)
{
	// 1. 임시 Temp
	T* Temp = nullptr;
	Temp = new T[_Right.m_Size]();

	// 2. 임시 Temp에 Right 넣어주고,
	for (size_t x = 0; x < _Right.m_Size; ++x)
	{
		Temp[x] = _Right[x];
	}

	for (size_t x = 0; x < this->CStack::m_Size; ++x)
	{
		_Right[x] = this->CStack::m_Ptr[x];
	}

	for (size_t x = 0; x < _Right.m_Size; ++x)
	{
		this->CStack::m_Ptr[x] = Temp[x];
	}

	size_t szTempSize = 0;
	size_t szTempTop = 0;

	szTempSize = _Right.m_Size;
	szTempTop = _Right.m_Top;

	_Right.m_Size = this->CStack::m_Size;
	_Right.m_Top = this->CStack::m_Top;

	this->CStack::m_Size = szTempSize;
	this->CStack::m_Top = szTempTop;

	SAFE_DELETE_ARRAY(Temp);
}

template<typename T>
inline void CStack<T>::Release()
{
	SAFE_DELETE(m_Ptr);
}

END
