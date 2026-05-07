#pragma once
/*
	이진 탐색 트리 Binary Search Tree
	-> 부모노드는 자식노드를 2개까지 가지고 있을 수 있다. Left, Right
	-> 부모보다 작으면 Left, 크면 Right로 들어간다. 

	-> 이로인해 자동으로 정렬이 된다. 
	-> 탐색이 O(logN)이지만 하지만 데이터 들어오는 경우에 따라서 최악의 경우 O(N)이다. 
	-> 보통 데이터 저장후 탐색 용도로 많이 사용된다. 

	-> 파생 트리 구조에는
	-> 레드-블랙 트리, AVL 트리등이 있다. (이들은 자동으로 균형을 맞춰주어서 탐색 복잡도를 logN으로 유지하려고 한다. 
*/

template<typename Key, typename Value>
class CBinaryTreeNode
{
public:
	Key		mKey;
	Value	mData;

public:
	CBinaryTreeNode<Key, Value>* mParent = nullptr;	//부모노드 

	CBinaryTreeNode<Key, Value>* mLeft = nullptr;	//내 왼쪽 자식
	CBinaryTreeNode<Key, Value>* mRight = nullptr;	//내 오른쪽 자식

	CBinaryTreeNode<Key, Value>* mNext = nullptr;	//나보다 큰 키값
	CBinaryTreeNode<Key, Value>* mPrev = nullptr;	//나보다 작은 키값
};

template<typename Key, typename Value>
class CBinaryTreeIterator
{
public:
	CBinaryTreeNode<Key, Value>* mNode = nullptr;

//연산자 

};

template<typename Key, typename Value>
class CBinaryTree
{
private:
	//using NODE = CBinaryTreeNode<Key, Value>;
	typedef CBinaryTreeNode<Key, Value> NODE;
public:
	typedef CBinaryTreeIterator<Key, Value> iterator;

public:
	NODE* mRoot = nullptr;
	NODE* mBegin = nullptr;
	NODE* mEnd = nullptr;
	int mSize = 0;

public:
	void insert(const Key& key, const Value& data)
	{
		NODE* pNewNode = new NODE();
		pNewNode->mKey = key;
		pNewNode->mData = data;

		if (mRoot == nullptr)
		{
		
			mRoot = pNewNode;


			++mSize;

			return;
		}
		
		if (mRoot != nullptr)
		{
			NODE* CurrentNode = mRoot;
			NODE* ParentNode = nullptr;
			
			while (CurrentNode != nullptr)
			{
				ParentNode = CurrentNode;

				if (key < CurrentNode->mKey)
				{
					CurrentNode = CurrentNode->mLeft;
				}
				else if (key > CurrentNode->mKey)
				{
					CurrentNode = CurrentNode->mRight;
				}
				else
				{
					// 중복 키 처리: 덮어쓰기 또는 무시
					CurrentNode->mData = data;
					delete pNewNode;

					pNewNode = nullptr;

					return;
				}

			}

			if (key < ParentNode->mKey)
			{

				pNewNode->mParent = ParentNode;

				ParentNode->mPrev = pNewNode;

				ParentNode->mLeft = pNewNode;
			}
			else
			{
				pNewNode->mParent = ParentNode;

				ParentNode->mNext = pNewNode;

				ParentNode->mRight = pNewNode;
			}
		}
		++mSize;
	}
public:
	Value NodeFind(const Key& key)
	{
		NODE* pResultNode = CBinaryTree::NodeFind(key, mRoot);

		return pResultNode->mData;
	}

private:
	NODE* NodeFind(const Key& key, NODE* pNode)
	{
		NODE* CurrentNode = pNode;

		while (CurrentNode != nullptr)
		{
			if (key == CurrentNode->mKey)
			{
				NODE* pResult = CurrentNode;

				CurrentNode = nullptr;

				return pResult;
			}
			else if (key < CurrentNode->mKey)
			{
				return CBinaryTree::NodeFind(key, CurrentNode->mPrev);	
			}
			else if (key > CurrentNode->mKey)
			{
				return CBinaryTree::NodeFind(key, CurrentNode->mNext);
			}
		}
	}

private:
	

};