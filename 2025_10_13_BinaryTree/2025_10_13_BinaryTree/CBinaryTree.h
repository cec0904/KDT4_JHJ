#pragma once

#include <Function/Define.h>
#include <Function/Function.h>
#include <Windows.h>
#include <utility>

BEGIN(JHJ)

template<typename Key, typename Value>
class CBinaryTreeNode
{
public:
	// 노드는 Key랑 Value
	Key		mKey;
	Value	mData;

public:
	CBinaryTreeNode()
		: mKey(Key())
		, mData(Value())
		, mParent(nullptr)
		, mLeft(nullptr)
		, mRight(nullptr)
		, mNext(nullptr)
		, mPrev(nullptr)
	{

	}

	virtual ~CBinaryTreeNode()
	{
		
	}

public:
	// 01. 부모
	CBinaryTreeNode<Key, Value>* mParent;

	CBinaryTreeNode<Key, Value>* mLeft;
	CBinaryTreeNode<Key, Value>* mRight;

	// 01-01. 리스트 형식으로 다음 노드가 무엇인지 (그래야 계산하기 쉬워짐)[순서]
	CBinaryTreeNode<Key, Value>* mNext;
	CBinaryTreeNode<Key, Value>* mPrev;	
};

template<typename Key, typename Value>
class CBinaryTreeIterator
{
public:
	using NODE = CBinaryTreeNode<Key, Value>;
	using ITERATOR = CBinaryTreeIterator<Key, Value>;

public:
	NODE* mNode;
	
public:
	CBinaryTreeIterator()
		: mNode(nullptr)
	{

	}

	CBinaryTreeIterator(NODE* pNode)
		: mNode(pNode)
	{

	}

	virtual ~CBinaryTreeIterator()
	{

	}

public:
	// 전위 증가
	const ITERATOR& operator++()
	{
		if (nullptr != mNode)
		{
			mNode = mNode->mNext;
		}

		return (*this);
	}

	// 후위 : 후위는 무조건 매개변수로 INT 넣어줘야함! 문법이다.
	const ITERATOR operator++(INT)
	{
		// 현재 상태 저장
		ITERATOR TempIter = (*this);
		// 그리고 ++
		++(*this);

		// return 싹
		return TempIter;
	}

	// 전위 감소
	const ITERATOR& operator--()
	{
		if (nullptr != mNode)
		{
			mNode = mNode->mPrev;

		}

		return (*this);
	}

	// 후위 감소
	const ITERATOR operator--(INT)
	{
		// 현재 상태 넣고,
		ITERATOR TempIter = (*this);
		// -- 해주고
		--(*this);
		// 반환
		return TempIter;
	}

	// 화살표 연산자
	const ITERATOR* operator ->()
	{
		return (this);
	}

	// 역참조 연산자
	auto& operator*() const
	{
		return (this->mNode->mData);
	}

	// == 동등
	BOOL& operator== (const ITERATOR& _Other) const
	{
		return (this->mNode == _Other.mNode) ? TRUE : FALSE;
	}

	// != 다르다
	BOOL& operator != (const ITERATOR& _Other) const
	{
		return (this->mNode != _Other.mNode) ? TRUE : FALSE;
	}

};

template<typename Key, typename Value>
class CBinaryTree
{
public:
	using NODE = CBinaryTreeNode<Key, Value>;
	using ITERATOR = CBinaryTreeIterator<Key, Value>;

public:
	// 데이터를 들고 있는다.
	NODE* mRoot;
	NODE* mBegin; 
	NODE* mEnd;
	NODE* mLast;

	// Size
	size_t	mSize;

public:
	CBinaryTree()
		: mRoot(nullptr)
		, mBegin(nullptr)
		, mEnd(nullptr)
		, mLast(nullptr)
		, mSize(0)
	{
		mEnd = new NODE();
	}

	virtual ~CBinaryTree()
	{
		CBinaryTree::clear();
		Safe_Delete(mEnd);
	}

public:
	ITERATOR begin() const
	{
		return ITERATOR(mBegin);
	}

	ITERATOR end() const
	{
		return ITERATOR(mEnd);
	}

	

	// void insert(const Key& _key, const Value& _data)
	// 난 std::pair로 넣었음.
	void insert(const std::pair<Key, Value> _llist)
	{
		// 노드 하나 만들고, 힙 영역에
		NODE* pNewNode = new NODE();  

		// std::pair로 Key 값 넣어주고,
		pNewNode->mKey = _llist.first;
		// std::pair로 Value 값 넣어주고,
		pNewNode->mData = _llist.second;

		// 01. 처음에 들어온 거니까.
		if (mRoot == nullptr)
		{
			mRoot = pNewNode;
			mBegin = pNewNode;
			mLast = pNewNode;

			// end는 마지막 요소의 다음을 가리킴. 그래서 새로운 노드의 다음이 end
			pNewNode->mNext = mEnd;  

			// 사이즈 증가
			++mSize;
			return;
		}

		// 02. 처음이 아니라면,
		NODE* CurrentNode = mRoot;
		NODE* ParentNode = nullptr;

		while (CurrentNode != nullptr && CurrentNode != mEnd)
		{
			ParentNode = CurrentNode;

			// 02-01. 작으니까 왼쪽에 추가 해야함.
			if (_llist.first < CurrentNode->mKey)
			{
				CurrentNode = CurrentNode->mLeft;  
			}
			// 02-02. 크니까 오른쪽에 추가 해야함.
			else if (_llist.first > CurrentNode->mKey)
			{
				CurrentNode = CurrentNode->mRight;  
			}
			// 02-03. 만약에 같은 키 값이 들어왔다면,
			else
			{
				// 01. 값만 새로운 값으로 업데이트
				CurrentNode->mData = _llist.second;
				// 01 - 01. 그리고 할당한 New Node는 필요없으니까 해제.
				Safe_Delete(pNewNode);

				return;
			}
		}

		// 부모 자식 관계 설정
		pNewNode->mParent = ParentNode;

		// 작으니까 왼쪽
		if (_llist.first < ParentNode->mKey)
		{
			// 왼쪽에 새로운 노드 싹싹
			ParentNode->mLeft = pNewNode;

			// 새로 들어온 것이 다음이 부모노드
			pNewNode->mNext = ParentNode;  
			// 부모 노드의 이전 노드
			pNewNode->mPrev = ParentNode->mPrev;  

			if (ParentNode->mPrev != nullptr)
			{
				
				// 그리고 새로운 노드가 그 사이에 들어온거니까 부모 이전꺼의 다음을 새로운 노드로 넣는다.
				ParentNode->mPrev->mNext = pNewNode;  
			}
			else
			{
				// 이전 것이 nullptr 이라면, mBegin : 첫 번쨰 요소를 가리킴.
				mBegin = pNewNode;  
			}

			// 부모의 이전을 새로운 노드로 연결
			ParentNode->mPrev = pNewNode;  
		}
		// 크니까 오른쪽
		else
		{
			// ������ �ڽ����� ����
			ParentNode->mRight = pNewNode;

			// �� ����� ������ �θ�
			pNewNode->mPrev = ParentNode;

			// �� ����� ������ �θ��� ����
			pNewNode->mNext = ParentNode->mNext;  

			if (ParentNode->mNext != nullptr && ParentNode->mNext != mEnd)
			{
				ParentNode->mNext->mPrev = pNewNode;
			}
			else
			{
				mLast = pNewNode; 
				pNewNode->mNext = mEnd;  
			}
			ParentNode->mNext = pNewNode;  
		}

		++mSize;

	}

	size_t size() const
	{
		return mSize;
	}

	BOOL empty() const
	{
		return (mSize == 0) ? TRUE : FALSE;
	}

	std::pair<Key, Value> find(const Key& key)
	{
		NODE* pResultNode = findNode(key);

		// end 반환
		if (pResultNode == nullptr)
		{
			pResultNode->mKey = Key();
			pResultNode->mData = Value();

			std::pair <Key, Value> EndResult = std::make_pair(pResultNode->mKey, pResultNode->mData);

			return EndResult;
		}

		std::pair<Key, Value> Result = std::make_pair(pResultNode->mKey, pResultNode->mData);

		return Result;
	}

	private:
		NODE* findNode(const Key& key)
		{
			return CBinaryTree::NodeFind(key, mRoot);
		}

		NODE* NodeFind(const Key& key, NODE* pNode)
		{
			// 01. 노드가 nullptr 이거나, mEnd를 만난다면,
			if (pNode == nullptr || pNode == mEnd)
			{
				// nullptr 반환
				return nullptr;
			}

			// 02. 만났다면, 그 노드 반환
			if (key == pNode->mKey)
			{
				return pNode;
			}

			// 작아?
			if (key < pNode->mKey)
			{
				// 타고 들어가
				return CBinaryTree::NodeFind(key, pNode->mLeft);
			}
			// 커?
			else
			{
				// 타고 들어가
				return CBinaryTree::NodeFind(key, pNode->mRight);
			}
		}

		void ClearNode(NODE* node)
		{
			if (node == nullptr || node == mEnd)
			{
				return;
			}

			

			// 무조건 맨 아래부터 싹
			// 왼쪽 서브트리
			CBinaryTree::ClearNode(node->mLeft);

			// 무조건 맨 아래부터 싹
			// 오른쪽 서브트리
			CBinaryTree::ClearNode(node->mRight); 

			Safe_Delete(node);
		}

	void clear()
	{
		CBinaryTree::ClearNode(mRoot);
		SAFE_NULL(mRoot);
		SAFE_NULL(mBegin);
		SAFE_NULL(mLast);

		mSize = 0;
	}

};

END