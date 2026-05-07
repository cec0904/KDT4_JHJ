#pragma once
#include "Engine_Defines.h"

BEGIN(Engine)
class CColliderBase;
class CCollisionQuadTree;
class CScene;
END


BEGIN(Engine)
class CSceneCollision
{
	friend class CScene;

private:
	CSceneCollision();
	virtual ~CSceneCollision();

private:
	//충돌할 충돌체들을 모아둔다.
	std::vector<CSharedPtr<CColliderBase>> mColliderList2D;
	std::vector<CSharedPtr<CColliderBase>> mColliderList3D;

	CCollisionQuadTree* mQuadTree = nullptr;
	CScene* mScene = nullptr;

public:
	void AddCollider(CColliderBase* Collider);

public:
	BOOL Init();
	HRESULT Update(FLOAT DeltaTime);
	HRESULT Render(FLOAT DeltaTime);
	void ReturnNodePool();

};
END

