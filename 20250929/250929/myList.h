#pragma once

/*
	템플릿을 이용해서 나만의 list 자료구조 만들어보기

	클래스
	리스트, 노드, 반복자

	필요한 기능
	push_front
	push_back
	pop_front
	pop_back
	empty
	size
	clear

	//반복자
	begin
	end
	insert
	erase
	//remove?
*/

//노드
template<typename T>
class CListNode
{
	template<typename T>
	friend class CMyLinkedList;
	template<typename T>
	friend class CListIterator;

public:
	CListNode()
	{
	}
	~CListNode()
	{
	}
private:
	T mData;							// 데이터 
	CListNode<T>* mNext = nullptr;	//내 다음 노드 주소
	CListNode<T>* mPrev = nullptr;	// 내 이전 노드 주소 

};

//반복자
template<typename T>
class CListIterator
{
	template<typename T>
	friend class CMyLinkedList;

public:
	CListIterator() = default;
	~CListIterator() = default;

private:
	CListNode<T>* mNode = nullptr;
public:
	/*
		예외조건들 찾아서 assert 추가해주기 
	*/
	// == != ++ -- *(역참조 )
	bool operator ==(const CListIterator& iter)
	{
		return mNode == iter.mNode;
	}

	bool operator !=(const CListIterator& iter)
	{
		return mNode != iter.mNode;
	}

	//
	const CListIterator<T>& operator++()	//전위
	{
		mNode = mNode->mNext;
		return *this;
	}

	const CListIterator<T>& operator++(int)	//후위 연산자	//매개변수 파라미터에 int를 적어주면 후위라고 약속한다. 
	{
		CListIterator<T> iter; //지금 노드 주소를 저장해두고 
		iter.mNode = mNode;
		mNode = mNode->mNext;	//지금을 다음으로 옮긴다음
		return iter;//후위니까 이전껄 반환해준다. 
	}

	const CListIterator<T>& operator--()	//전위
	{
		mNode = mNode->mPrev;
		return *this;
	}

	const CListIterator<T>& operator--(int)	//후위 연산자	//매개변수 파라미터에 int를 적어주면 후위라고 약속한다. 
	{
		CListIterator<T> iter; //지금 노드 주소를 저장해두고 
		iter.mNode = mNode;
		mNode = mNode->mPrev;	//지금을 다음으로 옮긴다음
		return iter;//후위니까 이전껄 반환해준다. 
	}

	T& operator*()	//역참조 구현 
	{
		//mNode가 nulltpr인경우  
		return mNode->mData;
	}
};


//리스트 자료구조 
template<typename T>
class CMyLinkedList
{
private:
	using NODE = CListNode<T>;	//CListNode 클래스를 NODE라고 지칭한다. 

	NODE* mBegin; // 리스트의 시작지점 
	NODE* mEnd;	// 리스트의 끝지점 
	int mSize;
	
public:
	using iterator = CListIterator<T>;

public:
	CMyLinkedList()
	{
		mBegin = new NODE;
		mBegin->mData = (int)&mBegin;
		mEnd = new NODE;
		mEnd->mData = (int)&mEnd;

		//friend 클래스를 선언했기 때문에 private라도 사용가능하다. 
		mBegin->mNext = mEnd;
		mEnd->mPrev = mBegin;
	}
	~CMyLinkedList()
	{
		clear();	//동적할당 해제 
		delete mBegin;
		delete mEnd;
	}

public:
	void push_back(const T& _data)
	{
		NODE* node = new NODE;

		node->mData = _data;	//데이터 넣어주고 

		//포인터 연결해주기
		NODE* Prev = mEnd->mPrev;

		//1
		Prev->mNext = node;
		//2
		node->mPrev = Prev;

		//3
		mEnd->mPrev = node;
		//4
		node->mNext = mEnd;

		++mSize;
	}

	void push_front(const T& data)
	{
		//앞에다 데이터를 넣는 함수를 만들고싶다. 
		//넣는 위치는 
		//mbegin 이랑 mBegin->mNext 사이가 될거같은데?

		// 새로운 노드를 생성하고 
		NODE* Node = new NODE;
		// 새로운 노드에 데이터를 넣어준다
		Node->mData = data;

		//mNext 노드를 미리 받아두자!
		NODE* NextNode = mBegin->mNext;

		// mBegin의 mNext를 새로운 노드로 하고 
		mBegin->mNext = Node;
		//새로운 노드의 mPrev를 mBegin으로 하고 
		Node->mPrev = mBegin;

		// mNext의 노드의 mPrev 를 새로운 노드로 하고 
		NextNode->mPrev = Node;
		// 새로운 노드의 mNext를 mNext노드로 넣어준다. 
		Node->mNext = NextNode;

		// 리스트 크기 1 증가시킨다. 
		++mSize;
	}

	void pop_back()
	{
		if (mSize <= 0)
			return;

		NODE* DeleteNode = mEnd->mPrev;

		NODE* PrevNode = DeleteNode->mPrev;	//이친구를 mEnd 노드랑연결 시켜주고 

		//연결작업 
		PrevNode->mNext = mEnd;
		mEnd->mPrev = PrevNode;

		//그리고 나서 DeleteNode를 제거시켜준다. 
		delete DeleteNode;
		--mSize;
	}

	void pop_front()
	{
		NODE* DeleteNode = mBegin->mNext;

		NODE* NextNode = DeleteNode->mNext; //지울 노드의 다음 노드 

		mBegin->mNext = NextNode;
		NextNode->mPrev = mBegin;

		delete DeleteNode;
		--mSize;
	}

	bool empty() const
	{
		return mSize == 0;
	}

	int size() const
	{
		return mSize;
	}

	void clear()
	{
		NODE* node = mBegin->mNext;	//시작 노드를 가져온다. 
		while (node != mEnd)
		{
			NODE* next = node->mNext;
			delete node;
			node = next;
		}

		mBegin->mNext = mEnd;
		mEnd->mPrev = mBegin;
		mSize = 0;

	}
	////////////////반복자들 
public:
	iterator begin()
	{
		iterator iter;
		iter.mNode = mBegin->mNext;
		return iter;
	}

	iterator end()
	{
		iterator iter;
		iter.mNode = mEnd;
		return iter;
	}
	
	iterator insert(const iterator& iter , const T& data)
	{
		

		NODE* Node = new NODE;	// 이거 삽입할건데 
		Node->mData = data;	//삽입할 새로운 노드에 데이터를 넣어준다. 

		NODE* Prev = iter.mNode->mPrev;
		Prev->mNext = Node;
		Node->mPrev = Prev;

		Node->mNext = iter.mNode;
		iter.mNode->mPrev = Node;

		++mSize;

		iterator reusltiter;
		reusltiter.mNode = Node;

		return reusltiter;
	}

	iterator erase(const iterator& iter)
	{
		if (mSize <= 0)
			return end();

		NODE* Prev = iter.mNode->mPrev;
		NODE* Next = iter.mNode->mNext;

		delete iter.mNode;

		//양쪽 연결 
		Prev->mNext = Next;
		Next->mPrev = Prev;
		--mSize;

		iterator resultiter;
		resultiter.mNode = Next;
		return resultiter;
	}
};

