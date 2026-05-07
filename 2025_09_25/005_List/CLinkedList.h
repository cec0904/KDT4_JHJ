#pragma once

template <typename T>
struct NodeData 
{
	T m_Data;

	NodeData* NodePrev = nullptr;
	NodeData* NodeNext = nullptr;

	NodeData(const T& val)
		: m_Data(val)
		, NodePrev(nullptr)
		, NodeNext(nullptr) 
	{
	}
};

template <typename T>
class CIterator
{
private:
	template <typename T>
	friend class CLinkedList;

public:
	CIterator()
		: m_Node(nullptr)
	{

	}

	virtual ~CIterator()
	{

	}

public:
	bool operator == (const CIterator& _iter)
	{
		return m_Node == _iter.m_Node;
	}

	bool operator != (const CIterator& _iter)
	{
		return m_Node != _iter.m_Node;
	}

	// 전위
	const CIterator<T>& operator++()
	{
		this->m_Node = this->m_Node->NodeNext;
	}

	// 매개변수 파라미터에 int 라고 적으면 후위라고 약속
	// 다른 타입을 적으면 후위라고 인식 안함.
	const CIterator<T>& operator++(int)
	{
		CIterator<T> iter; // 지금 노드 주소를 저장;
		iter.m_Node = this->m_Node;
		this->m_Node = this->m_Node->NodeNext;
		return iter;
	}

private:

	// 템플릿 클래스 안에 내부의 타입을 사용할 때 컴파일러한테 알려줘야 한다.
	NodeData<T>* m_Node;

};


template <typename T>
class CLinkedList
{
private:
	template <typename T>
	friend class CIterator;

	

public:
	using iter = CIterator<T>;

public:
	iter begin()
	{
		iter iter;
		iter.m_Node = iter.m_Node->NodeNext;

		return iter;
	}

	iter end()
	{
		iter iter;
		iter.m_Node = iter.m_Node->NodeNext;
		return iter;
	}

public:
	CLinkedList()
		
	{
		
	}

	virtual ~CLinkedList()
	{
		CLinkedList::Free();
	}
public:
	void push_back(const T& _Val)
	{
		// Node에 데이터 싸악 넣어주고,
		NodeData<T>* pNewNode = new NodeData<T>(_Val);

		if (m_pHead == nullptr)
		{
			m_pHead = pNewNode;
		}
		else
		{
			NodeData<T>* CurrentNode = m_pHead;

			while (CurrentNode->NodeNext != nullptr)
			{
				CurrentNode = CurrentNode->NodeNext;
			}

			// 연결
			CurrentNode->NodeNext = pNewNode;
			pNewNode->NodePrev = CurrentNode;
		}
		++m_Size;
	}

	void push_front(const T& _Val)
	{
		NodeData<T>* pNewNode = new NodeData<T>(_Val);

		if (m_pHead == nullptr)
		{
			m_pHead = pNewNode;
		}
		else
		{
			NodeData<T>* CurrentNode = m_pHead;

			// 이전 노드가 nullptr 일 떄까지 반복
			while (CurrentNode->NodePrev != nullptr)
			{
				CurrentNode = CurrentNode->NodePrev;
			}

			// 연결
			// 헤드 노드 이전에 새로운 노드 넣어주고
			CurrentNode->NodePrev = pNewNode;
			//새로운 노드 다음에 지금 노드 넣어주고,
			pNewNode->NodeNext = CurrentNode;

			// 새로운 노드가 곧 헤드이니까 m_pHead에 삽입
			m_pHead = pNewNode;

			++m_Size;
		}
	}

	const T& back()
	{
		NodeData<T>* CurrentNode = m_pHead;

		// 다음 노드가 nullptr일 때까지 반복
		while (CurrentNode->NodeNext != nullptr)
		{
			CurrentNode = CurrentNode->NodeNext;
		}

		return CurrentNode->m_Data;
	}

	const T& front()
	{
		NodeData<T>* CurrentNode = m_pHead;

		return CurrentNode->m_Data;
	}

	size_t size()
	{
		if (m_Size <= 0)
		{
			return 0;
		}
		else
		{
			return m_Size;
		}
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
	void Free()
	{
		if (m_pHead != nullptr)
		{
			delete m_pHead;
			m_pHead = nullptr;
		}
	}
private:
	// 더미 노드를 가리킨다.
	NodeData<T>* m_pHead = nullptr;
	int			m_Size = 0;
};



