#pragma once
#include <Engine/CSceneObject.h>
#include <Engine/CGameEngineCooldownTimer.h>

BEGIN(Engine)
class CSpriteComponent;
class CColliderBase;
class CColliderOBB2D;
class CAnimation2D;
END

BEGIN(Client)
// 상태 관리 열거형
enum class EState
{
	Move,       // 이동 중
	JumpIntro,  // 점프 준비 (애니메이션 대기)
	JumpInter,  // 점프 시작 (상승/전환)
	JumpLoop    // 공중 루프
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
	Engine::CSharedPtr<Engine::CSpriteComponent> mRenderer;
	Engine::CSharedPtr<Engine::CColliderOBB2D> mCollider;
	Engine::CAnimation2D* mAnimation = nullptr;

	Engine::CGameEngineCooldownTimer mJumpWaitTimer;

	
	EState mState = EState::Move;

	Engine::FVector3D mVelocity;
	float mGravity = 2000.0f;

	void JumpToPlayer();
};
END