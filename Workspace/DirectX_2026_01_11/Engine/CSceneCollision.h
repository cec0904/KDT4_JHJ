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
	std::vector<CSharedPtr<CColliderBase>> mColliderList2D = {};
	std::vector<CSharedPtr<CColliderBase>> mColliderList3D = {};

	CCollisionQuadTree* mQuadTree = nullptr;
	CScene* mScene = nullptr;

	// 충돌체 인터벌
	//float mInterval = 0.016f;
	float mInterval = 0.000f;
	float mIntervalTime = 0.0f;

public:
	void AddCollider(CColliderBase* Collider);

public:
	BOOL Init();
	HRESULT Update(float DeltaTime, class CSceneUIManager* UIManager, class CInput* Input);
	HRESULT Render(FLOAT DeltaTime);
	void ReturnNodePool();

private:
	void Free();
};
END

