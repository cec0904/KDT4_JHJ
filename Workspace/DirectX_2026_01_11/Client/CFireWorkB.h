#pragma once
#include <Engine/CSceneObject.h>
#include <Engine/CGameEngineCooldownTimer.h>
#include "CCupHeadGameDataBase.h"

BEGIN(Engine)
class CSpriteComponent;
class CColliderBase;
class CColliderOBB2D;
class CColliderSphere2D;
class CAnimation2D;
END

BEGIN(Client)
class CFireWorkB : public Engine::CSceneObject
{
	friend class CScene;

public:
	CFireWorkB();
	virtual ~CFireWorkB();

	virtual BOOL Init() override;
	virtual HRESULT Update(FLOAT DeltaTime) override;

protected:
	void OnCollisionBegin(const Engine::FVector3D& HitPoint, Engine::CColliderBase* Dest);

protected:
	Engine::CSharedPtr<Engine::CSpriteComponent> mRenderer;
	Engine::CSharedPtr<Engine::CColliderSphere2D> mCollider;
	Engine::CAnimation2D* mAnimation = nullptr;

protected:
	Engine::CGameEngineCooldownTimer mJumpWaitTimer;

	bool mIsJumping = false;
	Engine::FVector3D mVelocity;
	float mGravity = CCupHeadGameDataBase::DataAcess.FIREWORK_GRAVITY;

public:
	void JumpToPlayer();
	void Update_FireWork_B_State(float DeltaTime);
};
END