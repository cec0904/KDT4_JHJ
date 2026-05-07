#pragma once
#include <Engine/CSceneObject.h>
#include <Engine/CGameEngineCooldownTimer.h>

#include "CCupHeadGameDataBase.h"

BEGIN(Engine)
class CSpriteComponent;
class CAnimation2D;
class CColliderBase;
class CColliderOBB2D;
class CSceneComponent;
class CAudioComponent;
END

BEGIN(Client)
class CCarrotilleryProjectile : public CSceneObject
{
	friend class Engine::CScene;

protected:
	CCarrotilleryProjectile();
	CCarrotilleryProjectile(const CCarrotilleryProjectile& Prototype);
	CCarrotilleryProjectile(CCarrotilleryProjectile&& Prototype) noexcept;
	virtual ~CCarrotilleryProjectile();

protected:
	Engine::CSharedPtr<Engine::CAudioComponent> mAudio;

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
	virtual CCarrotilleryProjectile* Clone() override;

	// 추적할 대상
	CSharedPtr<Engine::CSceneObject> mTarget;

public:
	void SetTarget(Engine::CSceneObject* _Target);

	//속도 조절
	void SetSpeed(float Speed);

	// 삭제될 Y 높이
	void SetDestroyYPos(float YPos);

	/// <summary>
	/// 해당 객체의 Hp를 하나 빼는 멤버 함수
	/// </summary>
	/// <param name="_Damage">빼고 싶은 값</param>
	void SetMinusHp(UINT _Damage)
	{
		this->mHp -= _Damage;
	}

public:
	// 이동 속도
	float mSpeed = CCupHeadGameDataBase::DataAcess.mCarrotilleryProjectileSpeed;

	int mHp = CCupHeadGameDataBase::DataAcess.mCarrotilleryProjectileHp;

	bool mIsExploding = false;

	// 회전 속도
	float mTurnSpeed = CCupHeadGameDataBase::DataAcess.mCarrotilleryProjectileTurnSpeed;

	float mDestroyYPos = CCupHeadGameDataBase::DataAcess.mCarrotilleryProjectileDestoryYPos;

	Engine::FVector3D mDirection = { 0.f, -1.0f, 0.f };

public:
	// 데미지 효과 타이머
	Engine::CGameEngineCooldownTimer mDamageEffectTimer;
public:
	Engine::CGameEngineCooldownTimer mHomingTimer;
	bool mIsHoming = true;
	void CreateExplode();

	void OnCollisionBegin(const Engine::FVector3D& HitPoint, Engine::CColliderBase* Dest);
	void OnExplodeAnimationEnd();
};
END