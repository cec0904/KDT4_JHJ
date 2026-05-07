#pragma once
#include <Engine/CSceneObject.h>

BEGIN(Engine)
class CSpriteComponent;
class CAnimation2D;
class CColliderOBB2D;
END

BEGIN(Client)

class COnionTearsProjectile : public Engine::CSceneObject
{
	friend class Engine::CScene;

protected:
	COnionTearsProjectile();
	COnionTearsProjectile(const COnionTearsProjectile& Prototype);
	COnionTearsProjectile(COnionTearsProjectile&& Prototype) noexcept;
	virtual ~COnionTearsProjectile();

protected:
	Engine::CSharedPtr<Engine::CSceneComponent> mRoot;
	Engine::CSharedPtr<Engine::CSpriteComponent> mRenderer;
	Engine::CSharedPtr<Engine::CColliderOBB2D>	mCollider;
	Engine::CAnimation2D* mAnimation = nullptr;

protected:
	// 기본 낙하 속도
	float mSpeed = 300.0f;

public:
	virtual BOOL Init() override;
	virtual HRESULT Update(FLOAT DeltaTime) override;
	virtual COnionTearsProjectile* Clone() override;

public:
	//속도 조절
	void SetSpeed(float Speed) 
	{ 
		mSpeed = Speed; 
	}

	// 충돌 콜백
	void OnCollisionBegin(const Engine::FVector3D& HitPoint, Engine::CColliderBase* Dest);
	void OnCollisionOverlap(const Engine::FVector3D& HitPoint, Engine::CColliderBase* Dest);
	void OnCollisionEnd(Engine::CColliderBase* Dest);

	void CreateTearDestroy(const Engine::FVector3D& HitPoint);
};
END