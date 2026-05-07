#pragma once
#include "MyArray.h"
#include <iostream>
/*
	
*/

template<typename Key, typename Value>
class CTreeNode
{
	template<typename Key, typename Value>
	friend class CTree;

public:
	Key			mKey;				//키 값
	Value		mValue;				//데이터 값 
	CTreeNode* mParent = nullptr;	//부모노드 
	CArray<CTreeNode*> mChild;		// 자식 노드들 
};

template<typename Key, typename Value>
class CTree
{
private:
	CTreeNode<Key, Value>* mRoot = nullptr;	//루트 노드 
	int mSize = 0;							//노드 갯수 

public:
	//insert 데이터 삽입 함수
	//어떤 키값, 어떤 데이터를, 누구의 자식으로 
	void insert(const Key& key, const Value& value, const Key& parentKey)
	{
		//내 key랑 value를 이용해서 노드를 만든다음
		CTreeNode<Key, Value>* newNode = new CTreeNode<Key, Value>;
		newNode->mKey = key;
		newNode->mValue = value;

		//부모키를 이용해서 부모를 찾기
		//애가 만약 루트라면?
		if (mRoot == nullptr)
		{
			//루트노드가 없을 경우 루트로 지정한다. 
			mRoot = newNode;
		}
		else
		{
			//root노드가 있으니까 부모 키값 찾기 부터 해야한다. 
			CTreeNode<Key, Value>* parentNode = FindNode(parentKey); //찾아와야하는다. 
			if (parentNode != nullptr)
			{
				// 부모의 자식으로 등록한다. 
				parentNode->mChild.push_back(newNode);
				// 자식의 부모를 등록한다. 
				newNode->mParent = parentNode;
			}
			else
			{
				//부모 키값을 찾지못했으므로 동적생성한 노드를 제거한다. 
				delete newNode;
				return;
			}
		}
		++mSize;
	}

	//찾기용 함수가 필요하다. 
	Value* find(const Key& key)	//애는 값을 찾아오는용도 
	{
		CTreeNode<Key, Value>* resultNode =  FindNode(key);
		if (resultNode != nullptr)
		{
			return &resultNode->mValue;
		}
		return nullptr;
	}

	int size()
	{
		return mSize;
	}

	bool empty()
	{
		return mSize == 0;
	}

	void clear()
	{
		clear(mRoot);
		mRoot = nullptr;	//댕글링 포인터~ : 쓰래기 포인터 존재하지 않는 녀석을 가리키는 포인터다.
		mSize = 0;
	}

private:

	CTreeNode<Key, Value>* FindNode(const Key& key)
	{
		return FindNode(key, mRoot);
	}

	CTreeNode<Key, Value>* FindNode(const Key& key, CTreeNode<Key, Value>* node)
	{
		if (node == nullptr)
		{
			return nullptr;
		}
		if (node->mKey == key)	//노드찾은거 아니야? 
		{
			return node;
		}

		for (auto iter = node->mChild.begin(); iter != node->mChild.end(); ++iter)
		{
			CTreeNode<Key, Value>* resultNode = FindNode(key, *iter);
			if (resultNode != nullptr)
			{
				return resultNode;
			}
		}
		return nullptr;
	}

	void clear(CTreeNode<Key, Value>* node)
	{
		if (node == nullptr)
		{
			return;
		}
		int ChildSize = node->mChild.size();
		for (int i = 0; i < ChildSize; ++i)
		{
			clear(node->mChild[i]);
		}

		delete node;
	}

};

