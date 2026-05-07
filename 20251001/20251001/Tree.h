#pragma once
#include <Windows.h>
#include <list>
#include <iterator>
#include <iostream>
#include "Function.h"


template<typename Key, typename Value>
class CTreeNode
{
public:
	CTreeNode()
		: mParent{nullptr}
		, mKey(Key())
		, mValue(Value())
		, mChild{}
	{

	}

	virtual ~CTreeNode()
	{
		CTreeNode::Free();
	}

public:
	void Free()
	{
		for (auto& _ptr : mChild)
		{
			Safe_Release(_ptr);
		}
	}

public:
	//키 값
	Key			mKey;
	//데이터 값
	Value		mValue;
	//부모노드  
	CTreeNode* mParent;	
	// 자식 노드들 
	std::list<CTreeNode*> mChild;		
};


template<typename Key, typename Value>
class CTree
{
private:
	typedef CTreeNode<Key, Value> NODE;
	typedef CTreeNode<Key, Value>* pNODE;
public:
	CTree()
		: m_Root{nullptr}
		, m_iSize(UINT())
	{

	}

	virtual ~CTree()
	{
		CTree::Free();
	}

public:
	// 1. 인서트
	inline void insert(std::pair<Key, Value> _pair, const Key& _parentKey)
	{
		// 2. 부모 노드가 없어?
		if (nullptr == m_Root)
		{
			//3. 노드 동적할당
			m_Root = new NODE();
			m_Root->mKey = _pair.first;
			m_Root->mValue = _pair.second;

			// 리턴
			return;
		}
		// 키가 중복됨?
		else if (FindNode(_pair.first) != nullptr)
		{
			return;
		}
		else
		{
			// 넣을 부모 노드를 찾아서...
			pNODE pParent = FindNode(_parentKey, m_Root);

			// 노드 하나 썩썩
			pNODE pNewNode = new NODE();
			// 새로운 노드에 부모 노드 지정
			pNewNode->mParent = pParent;
			// 키 넣어주고,
			pNewNode->mKey = _pair.first;
			// 값 넣어주고,
			pNewNode->mValue = _pair.second;

			// 차일드에 Push
			m_Root->mChild.push_back(pNewNode);

			++m_iSize;
		}
	}

public: 
	size_t size() const
	{
		return m_iSize;
	}

	void Free()
	{
		Safe_Release(m_Root);
	}

	bool Empty()
	{
		if (m_iSize <= 0)
		{
			return true;
		}
		else
		{
			return false;
		}
	}

private:
	pNODE FindNode(const Key& _Key)
	{
		// 키 값
		// 루트부터 돌아가야하니까
		pNODE Result = FindNode(_Key, m_Root);

		return Result;
	}

	inline pNODE FindNode(const Key& _key, const pNODE& _pNode)
	{
		// 루트에 바로 값이 있어?
		if (_pNode->mKey == _key)
		{
			return _pNode;
		}
		else
		{
			// begin
			auto iter = _pNode->mChild.begin();
			// end
			auto iterEnd = _pNode->mChild.end();

			// 계속 돌아~
			for (iter; iter != iterEnd; ++iter)
			{
				// 재귀를 돌면서
				pNODE ResultNode = FindNode(_key, *iter);

				// 있음?
				if (ResultNode != nullptr)
				{
					return ResultNode;
				}
			}

			// 없으면 nullptr
			return nullptr;
		}
	}

public:
	Value find(const Key& _key)
	{
		pNODE Result = FindNode(_key);

		return Result->mValue;
	}

	void clear()
	{
		CTree::NodeClear(m_Root);
	}

private:

	void NodeClear(pNODE _Node)
	{
		if (_Node == nullptr)
		{
			return;
		}

		size_t tSize = _Node->mChild.size();

		for (size_t x = 0; x < tSize; ++x)
		{
			for (auto iter = _Node->mChild.begin(); iter != _Node->mChild.end(); ++iter)
			{
				CTree::NodeClear(*iter);
			}
		}
	}



private:
	pNODE m_Root;
	UINT m_iSize;
};