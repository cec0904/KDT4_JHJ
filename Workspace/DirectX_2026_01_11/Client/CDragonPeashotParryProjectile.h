#pragma once
#include <Engine/CSceneObject.h>

BEGIN(Engine)
class CSpriteComponent;
class CAnimation2D;
class CColliderOBB2D;
class CSceneComponent;
class CMovementComponent;
END

BEGIN(Client)
class CDragonPeashotParryProjectile : public CSceneObject
{
	friend class Engine::CScene;

protected:
	CDragonPeashotParryProjectile();
	CDragonPeashotParryProjectile(const CDragonPeashotParryProjectile& Prototype);
	CDragonPeashotParryProjectile(CDragonPeashotParryProjectile&& Prototype) noexcept;
	virtual ~CDragonPeashotParryProjectile();

protected:
	Engine::CSharedPtr<Engine::CSceneComponent> mRoot;
	Engine::CSharedPtr<Engine::CSpriteComponent> mRenderer;
	Engine::CSharedPtr<Engine::CColliderOBB2D>	mCollider;
	Engine::CSharedPtr<Engine::CMovementComponent> mMovement;
	Engine::CAnimation2D* mAnimation = nullptr;

public:
	virtual BOOL Init() override;
	virtual HRESULT PreUpdate(FLOAT DeltaTime) override;
	virtual HRESULT Update(FLOAT DeltaTime) override;
	virtual CDragonPeashotParryProjectile* Clone() override;

public:
	// 속도 및 방향 설정
	void SetSpeed(float Speed);
	void SetDirection(const Engine::FVector3D& Dir);

public:
	float mSpeed = 800.0f;
	Engine::FVector3D mDirection = { -1.f, 0.0f, 0.0f };

public:
	// 충돌 처리
	void OnCollisionBegin(const Engine::FVector3D& HitPoint, Engine::CColliderBase* Dest);
	void OnCollisionOverlap(const Engine::FVector3D& HitPoint, Engine::CColliderBase* Dest);
	void OnCollisionEnd(Engine::CColliderBase* Dest);
};
END

