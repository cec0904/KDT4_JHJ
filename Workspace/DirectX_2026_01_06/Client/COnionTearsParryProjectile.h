#pragma once

#include <Engine/CSceneObject.h>

BEGIN(Engine)
class CSpriteComponent;
class CAnimation2D;
class CColliderOBB2D;
END

BEGIN(Client)
class COnionTearsParryProjectile : public CSceneObject
{
	friend class CScene;

protected:
	COnionTearsParryProjectile();
	COnionTearsParryProjectile(const COnionTearsParryProjectile& Prototype);
	COnionTearsParryProjectile(COnionTearsParryProjectile&& Prototype) noexcept;
	virtual ~COnionTearsParryProjectile();

protected:
	Engine::CSharedPtr<Engine::CSceneComponent> mRoot;
	Engine::CSharedPtr<Engine::CSpriteComponent> mRenderer;
	Engine::CSharedPtr<Engine::CColliderOBB2D>	mCollider;
	Engine::CAnimation2D* mAnimation = nullptr;

protected:
	float mSpeed = 300.f;

public:
	virtual BOOL Init() override;
	virtual HRESULT Update(FLOAT DeltaTime) override;
	virtual COnionTearsParryProjectile* Clone() override;

public:
	//속도 조절
	void SetSpeed(float Speed);
	
public:
	// 충돌 콜백
	void OnCollisionBegin(const Engine::FVector3D& HitPoint, Engine::CColliderBase* Dest);
	void OnCollisionOverlap(const Engine::FVector3D& HitPoint, Engine::CColliderBase* Dest);
	void OnCollisionEnd(Engine::CColliderBase* Dest);

	void CreateTearDestroyEffect(const Engine::FVector3D& HitPoint);
};
END

