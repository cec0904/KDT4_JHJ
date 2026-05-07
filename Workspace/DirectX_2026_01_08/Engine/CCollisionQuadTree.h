#pragma once
#include "Engine_Defines.h"

#define QUADTREE_CHILD_COUNT 4
#define QUADTREE_DIVISION_COUNT 5
#define QUADTREE_DEPTH_MAX 4

BEGIN(Engine)
class CScene;
class CColliderBase;
class CMesh;
class CShader;
class CTransformCBuffer;
class CColliderCBuffer;
END

BEGIN(Engine)
//우리 이진트리 만들어봤잖아요.
//이진 트리 만든다 생각합시다. 다만 노드가 2개였다면
//이제는 노드가 4개일 뿐이다. 

class CCollisionQuadTreeNode
{
	friend class CCollisionQuadTree;

private:
	CCollisionQuadTreeNode();
	virtual ~CCollisionQuadTreeNode();

private:
	// 씬
	CScene* mScene = nullptr;

	CCollisionQuadTree* mTree = nullptr;

	//부모 노드 
	CCollisionQuadTreeNode* mParant = nullptr;
	//자식노드 4개 
	CCollisionQuadTreeNode* mChild[QUADTREE_CHILD_COUNT] = {};
	//노드의 중앙 위치 
	FVector2D mCenter = {};
	//노드의 길이? 크기
	FVector2D mSize = {};

	// 트리의 깊이 
	int mDepth = 0;
	// 몇개라면 분할할지 
	int mDivisionCount = QUADTREE_DIVISION_COUNT;
	//해당 노드에 속한 충돌체들 
	std::vector<CSharedPtr<CColliderBase>> mColliderList = {};

#ifdef _DEBUG
	CTransformCBuffer* mTransformCBuffer = nullptr;

#endif // _DEBUG

public:
	void AddCollider(CColliderBase* Collider, std::vector<CCollisionQuadTreeNode*>& NodePool);
	void CreateChild(std::vector<CCollisionQuadTreeNode*>& NodePool);
	void Collision(float DeltaTime);
	void ReturnNodePool(std::vector<CCollisionQuadTreeNode*>& NodePool);
	HRESULT Render(FLOAT DeltaTime, CMesh* Mesh, CShader* Shader);

private:
	bool IsInCollider(class CColliderBase* Collider);
	void Free();
	

};
END

//풀은 생성했던 것을 지우지 않고, 계속 재활용 하는 것을 말한다.
BEGIN(Engine)
class CColliderBase;
class CMesh;
class CShader;
class CColliderCBuffer;
END


BEGIN(Engine)
class CCollisionQuadTree
{
	friend class CSceneCollision;

private:
	CCollisionQuadTree();
	virtual ~CCollisionQuadTree();

private:
	CScene* mScene = nullptr;
	CCollisionQuadTreeNode* mRoot = nullptr;
	int mDivisionCount = QUADTREE_DIVISION_COUNT;

	//노드 풀 : 이미 할당된 노드를 재사용
	std::vector<CCollisionQuadTreeNode*> mNodePool = {};

	// 재귀를 줄이기 위한 노드 충돌 리스트
	// 노드 내의 2개 이상의 충돌체가 있을 경우에만 충돌 검사를 하겠다.
	//노드들을 저장하기 위한 리스트

	std::vector<CCollisionQuadTreeNode*> mCollisionNodeList = {};

public:
#ifdef _DEBUG
	CSharedPtr<CMesh> mMesh = nullptr;
	CSharedPtr<CShader> mShader = nullptr;
	CColliderCBuffer* mColliderCBuffer = nullptr;
#endif // _DEBUG

public:
	void SetDivisionCount(int Count);
	void AddCollisionNodeList(CCollisionQuadTreeNode* Node)
	{
		mCollisionNodeList.emplace_back(Node);
	}

	void EraseCollisionNodeList(CCollisionQuadTreeNode* Node);

	
public:
	// 시점 함수
	bool Init();
	void AddCollider(CColliderBase* Collider);
	HRESULT Update(float DeltaTime);
	HRESULT Collision(float DeltaTime);
	HRESULT Render(float DeltaTime);
	void ReturnNodePool();

private:
	void Free();
};
END


