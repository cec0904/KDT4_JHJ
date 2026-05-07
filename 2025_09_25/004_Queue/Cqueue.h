#pragma once
#include "Windows.h"
#include "Function.h"
#include "Macro.h"

BEGIN(JHJ)

template <typename T>
class CQueue
{
public:
	CQueue()
		: m_Ptr(nullptr)
		, m_Top(0)
		, m_Bottom(0)
		, m_Capacity(0)
		, m_Size(0)
	{

	}

	virtual ~CQueue()
	{

	}

public:
	T& operator[](size_t _iIndex)
	{
		return m_Ptr[_iIndex];
	}

	void swap(JHJ::CQueue<T>& _Right)
	{
		// 1. 임시 Temp
		T* Temp = nullptr;
		Temp = new T[_Right.m_Size]();

		// 2. 임시 Temp에 Right 넣어주고,
		for (size_t x = 0; x < _Right.m_Size; ++x)
		{
			Temp[x] = _Right[x];
		}

		for (size_t x = 0; x < this->CQueue::m_Size; ++x)
		{
			_Right[x] = this->CQueue::m_Ptr[x];
		}

		for (size_t x = 0; x < _Right.m_Size; ++x)
		{
			this->CQueue::m_Ptr[x] = Temp[x];
		}

		size_t szTempSize = 0;
		size_t szTempTop = 0;
		size_t szTempBottom = 0;

		szTempSize = _Right.m_Size;
		szTempTop = _Right.m_Top;
		szTempBottom = _Right.m_Bottom;

		_Right.m_Size = this->CQueue::m_Size;
		_Right.m_Top = this->CQueue::m_Top;

		this->CQueue::m_Size = static_cast<int>(szTempSize);
		this->CQueue::m_Top = static_cast<int>(szTempTop);
		this->CQueue::m_Bottom = static_cast<int>(szTempBottom);

		SAFE_DELETE_ARRAY(Temp);
	}

	void push(const T& _Val)
	{
		if (m_Size >= m_Capacity)	// 메모리 재할당 
		{
			//mCapacity 가 0이면 1, 그외는 2배로 공간을 늘려준다. 
			m_Capacity = m_Capacity == 0 ? 1 : m_Capacity * 2;	//삼항연산자 

			T* newArr = new T[m_Capacity];
			for (size_t i = 0; i < m_Capacity; ++i)
			{
				newArr[i] = NULL;
			}

			for (size_t i = 0; i < m_Size; ++i)
			{
				newArr[i] = m_Ptr[i];
			}
			SAFE_DELETE(m_Ptr);
			m_Ptr = newArr;
		}
		m_Ptr[m_Size] = _Val;
		m_Size++;

		m_Top = m_Size - 1;
	}

	T front()
	{
		auto autoResult = m_Ptr[m_Bottom];
		m_Top = m_Size;

		return autoResult;
	}

	T back()
	{
		auto autoResult = m_Ptr[m_Top];
		m_Top = m_Size - 1;

		return autoResult;
	}

	void pop()
	{
		++m_Bottom;
		--m_Size;
		m_Top = m_Size - 1;
	}

	bool empty()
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

	size_t size()
	{
		return static_cast<size_t>(m_Size);
	}

	void Release()
	{
		SAFE_DELETE_ARRAY(m_Ptr);
	}

protected:

private:
	T* m_Ptr;
	INT m_Top;
	INT m_Bottom;
	INT m_Capacity;
	INT m_Size;
};

END