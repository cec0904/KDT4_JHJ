#pragma once
#include <Windows.h>
#include <memory.h>
#include <utility>
#include "Function.h"
#include "Define.h"

BEGIN(JHJ)

// 칸 아카데미

template <typename T>
class CArrayIterator
{
private:
	template <typename T>
	friend class CMyVector;

public:
	CArrayIterator()
	{

	}

	virtual ~CArrayIterator()
	{

	}

private:
	CMyVector<T>* mCArray = nullptr;
	INT m_index = -1;
};

template <typename T>
class CMyVector
{
private:
	T* m_pVector = nullptr;
	UINT m_Size = 0;
	UINT m_Capacity = 0;

private:
	void ReAlloc(INT _iCapacity)
	{
		m_Capacity = _iCapacity;

		// Begin, End를 표현할 공간을 위해서
		// 2개 더 추가해준다.
		T* newArray = new T[m_Capacity + 2];

		if (m_pVector != nullptr)
		{
			memcpy_s(newArray + 1, (_msize(newArray) * sizeof(T)), m_pVector + 1, (m_Size * sizeof(T)));

			Safe_Delete_Array(m_pVector);
		}

		m_pVector = newArray;
	}

public:
	void push_back(const T& _Val)
	{
		if (m_Size >= m_Capacity)
		{
			if (m_Capacity == 0)
			{
				// 처음에는 2할당
				CMyVector::ReAlloc(2);
			}
			else
			{
				// 그게 아니라면, m_Capacity * 2 할당
				UINT iNewCapacity = (m_Capacity * 2);
				CMyVector::ReAlloc(iNewCapacity);
			}
		}
		// 왜냐하면, 처음 하고, 마지막은 각각 Begin, End니까
		m_pVector[m_Size + 1] = _Val;
		++m_Size;
	}

	void push_back(T&& _Val)
	{
		if (m_Size >= m_Capacity)
		{
			if (m_Capacity == 0)
			{
				// 처음에는 2할당
				CMyVector::ReAlloc(2);
			}
			else
			{
				// 그게 아니라면, m_Capacity * 2 할당
				UINT iNewCapacity = (m_Capacity * 2);
				CMyVector::ReAlloc(iNewCapacity);
			}
		}
		// 소유권 이전
		m_pVector[m_Size + 1] = std::move(_Val);
		++m_Size;
	}

	void pop_back()
	{
		if (m_Size > 0)
		{
			--this->m_Size;
		}
	}

	size_t size() const
	{
		return static_cast<size_t>(this->m_Size);
	}

	size_t capacity() const
	{
		return static_cast<size_t>(this->m_Size);
	}

	bool empty()
	{
		bool bResult = (m_Size == 0) ? true : false;

		
		return bResult;
	}

	void clear()
	{
		for (size_t x = 1; x < (m_Size + 1); ++x)
		{
			m_pVector[x] = T();
		}

		m_Size = 0;
	}

	void resize(UINT _iNewSize)
	{
		if (_iNewSize > m_Capacity)
		{
			ReAlloc(_iNewSize);
		}

		m_Size = _iNewSize;
	}

	void reserve(UINT _iNewSize)
	{
		if (_iNewSize > m_Capacity)
		{
			ReAlloc(_iNewSize);
		}
	}

	T& operator [](int index)
	{
		return m_pVector[index + 1];	//앞에 begin이 있으니까 +1을 해준것이다. 
	}

public:
	CMyVector()
	{

	}

	virtual ~CMyVector()
	{
		Safe_Delete_Array(m_pVector);
	}
};
END
