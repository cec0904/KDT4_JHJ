#pragma once
template <typename T>
class CVector
{
public:
	CVector()
	{
		m_AllocPtr = new T[32]();

		m_Reserve = 32;
	}

	virtual ~CVector()
	{
		CVector::Release();
	}

	void Init()
	{
		size_t vecSize = (_msize(m_AllocPtr) / sizeof(T));

		for (size_t x = 0; x < vecSize; ++x)
		{
			m_AllocPtr[x] = NULL;
		}
	}

	size_t Capacity()
	{
		size_t vecSize = (_msize(m_AllocPtr) / sizeof(T));

		return vecSize;
	}

	size_t Size()
	{
		return m_Size;
	}

	void Resize(const INT& _Size)
	{
		auto* vecNewBuffer = new T[_Size];

		if (m_AllocPtr != nullptr)
		{
			for (size_t i = 0; i < m_Reserve; ++i)
			{
				vecNewBuffer[i] = m_AllocPtr[i];
			}

			// 기존 메모리 해제
			SAFE_DELETE_ARRAY(m_AllocPtr);
		}

		//복사
		m_AllocPtr = vecNewBuffer;

		vecNewBuffer = nullptr;

		m_Size = _Size;
	}

	void clear()
	{
		SAFE_DELETE_ARRAY(m_AllocPtr);
		m_Size = 0;
	}

	void Sort()
	{
		for (size_t y = 0; y < m_Size - 1; ++y)
		{
			for (size_t x = 0; x < m_Size - 1 - y; ++x)
			{
				if (m_AllocPtr[x] > m_AllocPtr[x + 1])
				{
					T temp = m_AllocPtr[x];
					m_AllocPtr[x] = m_AllocPtr[x + 1];
					m_AllocPtr[x + 1] = temp;
				}
			}
		}
	}

	void Reserve(const INT& _Size)
	{
		auto* vecNewBuffer = new T[_Size];

		if (m_AllocPtr != nullptr)
		{
			for (size_t i = 0; i < m_Size; ++i)
			{
				vecNewBuffer[i] = m_AllocPtr[i];
			}

			// 기존 메모리 해제
			SAFE_DELETE_ARRAY(m_AllocPtr);
		}

		//복사
		m_AllocPtr = vecNewBuffer;
		SAFE_DELETE_ARRAY(vecNewBuffer);

		m_Size = _Size;

	}

	void push_back(const T& _Value)
	{
		size_t vecNewCapacity = 0;
		size_t vecCheckCapacity = 0;

		size_t vecBeforeCapacity = Capacity();
		if ((m_Size >= vecBeforeCapacity))
		{
			// 용량이 부족하면 더 큰 메모리 할당

			vecCheckCapacity = Capacity();

			if (vecCheckCapacity == 0)
			{
				vecNewCapacity = 1;
			}
			else
			{
				vecNewCapacity = (Capacity() * 2);
			}

			auto* vecNewBuffer = new T[vecNewCapacity];

			if (m_AllocPtr != nullptr)
			{
				for (size_t i = 0; i < m_Size; ++i)
				{
					vecNewBuffer[i] = m_AllocPtr[i];
				}

				// 기존 메모리 해제
				SAFE_DELETE_ARRAY(m_AllocPtr);
			}

			//복사
			m_AllocPtr = vecNewBuffer;
			vecNewBuffer = nullptr;
		}

		// 새 요소 추가
		m_AllocPtr[static_cast<INT>(m_Size)] = _Value;
		++m_Size;

	}

	auto back()
	{
		T vecBackValue = m_AllocPtr[(m_Size - 1)];
		m_AllocPtr[(m_Size - 1)] = 0;

		--m_Size;

		return vecBackValue;
	}
	auto Front()
	{
		T vecBackValue = NULL;

		if (m_Size != 0)
		{
			vecBackValue = m_AllocPtr[(0)];
			m_AllocPtr[(0)] = 0;
			--m_Size;
		}
		
		return vecBackValue;
	}

	void Release()
	{
		SAFE_DELETE_ARRAY(m_AllocPtr);
		m_Size = 0;
	}

	// 연산자도 사용자 정의가 가능하다.
	// 키워드는 operator 라는 키워드를 사용할 수 있다.
	int& operator[](int index)
	{
		return m_AllocPtr[index];
	}

	// 이렇게 하면 size_t 반환 가능하다.
	operator size_t()
	{
		return m_Size;
	}
protected:

private:
	T* m_AllocPtr = nullptr;
	size_t m_Size = 0;
	size_t m_Reserve = 0;
};
