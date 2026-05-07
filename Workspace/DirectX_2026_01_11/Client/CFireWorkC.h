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
class CAudioComponent;
END

BEGIN(Client)
// 상태 관리 열거형
enum class EState
{
	// 이동 중
	Move,
	// 점프 준비 (애니메이션 대기)
	JumpIntro,
	// 점프 시작 (상승/전환)
	JumpInter,
	// 공중 루프
	JumpLoop    
};
END

BEGIN(Client)
class CFireWorkC : public Engine::CSceneObject
{
	friend class CScene;

public:
	CFireWorkC();
	virtual ~CFireWorkC();

	virtual BOOL Init() override;
	virtual HRESULT Update(FLOAT DeltaTime) override;

protected:
	void OnCollisionBegin(const Engine::FVector3D& HitPoint, Engine::CColliderBase* Dest);

protected:
	Engine::CSharedPtr<Engine::CAudioComponent> mAudio;

protected:
	Engine::CSharedPtr<Engine::CSpriteComponent> mRenderer;
	Engine::CSharedPtr<Engine::CColliderSphere2D> mCollider;
	Engine::CAnimation2D* mAnimation = nullptr;


protected:
	Engine::CGameEngineCooldownTimer mJumpWaitTimer;

	EState mState = EState::Move;

	Engine::FVector3D mVelocity;
	float mGravity = CCupHeadGameDataBase::DataAcess.FIREWORK_GRAVITY;

public:
	void JumpToPlayer();
	void Update_FireWork_C_State(float DeltaTime);

	void FireWork_JumpIntro_SoundOn(const bool& SoundOn);
	void FireWork_JumpLoop_SoundOn(const bool& SoundOn);
};
END