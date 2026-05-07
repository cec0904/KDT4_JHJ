#pragma once
#include <Engine/CSceneObject.h>

BEGIN(Engine)
class CSpriteComponent;
class CAnimation2D;
class CColliderOBB2D;
class CSceneComponent;
END

BEGIN(Client)
class CCarrotBeamProjectile : public CSceneObject
{
	friend class Engine::CScene;

protected:
	CCarrotBeamProjectile();
	CCarrotBeamProjectile(const CCarrotBeamProjectile& Prototype);
	CCarrotBeamProjectile(CCarrotBeamProjectile&& Prototype) noexcept;
	virtual ~CCarrotBeamProjectile();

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
	virtual CCarrotBeamProjectile* Clone() override;


	CSharedPtr<Engine::CSceneObject> mTarget;

public:
	void SetTarget(Engine::CSceneObject* _Target);

	//속도 조절
	void SetSpeed(float Speed);

	void SetFixedDirection(const Engine::FVector3D& Dir);

	void SetSharedHitFlag(std::shared_ptr<bool> Flag);

public:
	// 이동 속도

	bool mIsExploding = false;


	float mSpeed = CCupHeadGameDataBase::DataAcess.mCarrotBeamProjectileSpeed;
	float mDestroyYPos = CCupHeadGameDataBase::DataAcess.mCarrotBeamProjectileDestoryYPos;

	Engine::FVector3D mDirection = { 0.f, 0.0f, 0.0f };

	void SetDirection();

public:
	// 데미지 효과 타이머
	Engine::CGameEngineCooldownTimer mDamageEffectTimer;

	std::shared_ptr<bool> mSharedHitFlag;

public:
	// 충돌 처리
	void OnCollisionBegin(const Engine::FVector3D& HitPoint, Engine::CColliderBase* Dest);
	void OnCollisionOverlap(const Engine::FVector3D& HitPoint, Engine::CColliderBase* Dest);
	void OnCollisionEnd(Engine::CColliderBase* Dest);

public:
	bool TryApplyDamage();

};
END