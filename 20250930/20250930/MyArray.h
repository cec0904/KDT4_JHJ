#pragma once


/*
	! 반복자 만들거면 메모리 양끝 마감체크할 메모리도 추가해줘야한다.
	push_back
	pop_back
	size
	resize
	reserve
	clear
	empty

	연산자
	[]

	iterorater
	insert
	erase
	++
	--
	==


*/

template<typename T>
class CMyVector
{
public:
	CMyVector()
	{
		m_Ptr = new T[32]();

		m_Reserve = 32;
	}

	virtual ~CMyVector()
	{

	}

	void push_back(const T& _Val)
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

			if (m_Ptr != nullptr)
			{
				for (size_t i = 0; i < m_Size; ++i)
				{
					vecNewBuffer[i] = m_Ptr[i];
				}

				// 기존 메모리 해제
				if (m_Ptr != nullptr)
				{
					delete m_Ptr;
					m_Ptr = nullptr;
				}
			}
			//복사
			m_Ptr = vecNewBuffer;
			vecNewBuffer = nullptr;
		}

		// 새 요소 추가
		m_Ptr[static_cast<int>(m_Size)] = _Val;
		++m_Size;
	}

	size_t Capacity()
	{
		size_t vecSize = (_msize(m_Ptr) / sizeof(T));

		return vecSize;
	}

	void Resize(const int& _Size)
	{
		auto* vecNewBuffer = new T[_Size];

		if (m_Ptr != nullptr)
		{
			for (size_t i = 0; i < m_Reserve; ++i)
			{
				vecNewBuffer[i] = m_Ptr[i];
			}

			// 기존 메모리 해제
			if (m_Ptr != nullptr)
			{
				delete m_Ptr;
				m_Ptr = nullptr;
			}
		}

		//복사
		m_Ptr = vecNewBuffer;

		vecNewBuffer = nullptr;

		m_Size = _Size;
	}

	void Reserve(const int& _Size)
	{
		auto* vecNewBuffer = new T[_Size];

		if (m_Ptr != nullptr)
		{
			for (size_t i = 0; i < m_Size; ++i)
			{
				vecNewBuffer[i] = m_Ptr[i];
			}

			// 기존 메모리 해제
			if (m_Ptr != nullptr)
			{
				delete m_Ptr;
				m_Ptr = nullptr;
			}
		}

		//복사
		m_Ptr = vecNewBuffer;

		if (vecNewBuffer != nullptr)
		{
			delete vecNewBuffer;
			vecNewBuffer = nullptr;
		}

		m_Size = _Size;

	}

	size_t size()
	{
		return m_Size;
	}

	auto pop_back()
	{
		T vecBackValue = m_Ptr[(m_Size - 1)];
		m_Ptr[(m_Size - 1)] = 0;

		--m_Size;

		return vecBackValue;
	}

	auto Front()
	{
		T vecBackValue = NULL;

		if (m_Size != 0)
		{
			vecBackValue = m_Ptr[(0)];
			m_Ptr[(0)] = 0;
			--m_Size;
		}

		return vecBackValue;
	}

	void Release()
	{
		if (m_Ptr != nullptr)
		{
			delete m_Ptr;
			m_Ptr = nullptr;
		}
		m_Size = 0;
	}

	int& operator[](int index)
	{
		return m_Ptr[index];
	}

	void clear()
	{
		for (size_t x = 0; x < _msize(m_Ptr) / sizeof(T); ++x)
		{
			m_Ptr[x] = NULL;
		}

		m_Reserve = m_Size;

		m_Size = 0;
	}

	bool empty()
	{
		if (m_Size <= 0)
		{
			return true;
		}
		else
		{
			return false;
		}
	}

private:
	T* m_Ptr = nullptr;
	int m_Size = 0;
	size_t m_Reserve = 0;
	
};

template <typename T>
class CArrayIterator
{
	template<typename T>
	friend class CArray;
public:
	CArrayIterator() = default;
	~CArrayIterator() = default;
private:
	CArray<T>* m_pArray = nullptr;
	int mIndex = -1;

};

template <typename T>
class CArray
{
	template<typename T>
	friend class CArrayIterator;
public:
	using iterator = CArrayIterator<T>;
private:
	T* m_pArray = nullptr;
	int mSize = 0;
	int mCapacity = 0;
	
public:
	CArray()
	{
		m_pArray = new T[32]();
	}

	virtual ~CArray()
	{
		if (m_pArray != nullptr)
		{
			delete[] m_pArray;
		}
	}
};