#pragma once
#include <Engine/CGameEngineCooldownTimer.h>

#include <Engine/Engine_Defines.h>

#include <Engine/CSceneObject.h>

#include "Client_Defines.h"

BEGIN(Engine)
class CGameEngineCooldownTimer;
class CSpriteComponent;
class CAnimation2D;
class CColliderOBB2D;
class CColliderBase;
class CAudioComponent;
END

BEGIN(Client)
namespace ECarrotBossState
{
	enum Type
	{
		None,
		Idle,
		Idle_Beam,
		Beam,
		Faint,
		End
	};
}
END

BEGIN(Client)
class CCupHeadGameDataBase;
class CCarrotilleryProjectile;
class CCarrotBeamProjectile;
END

BEGIN(Client)
class CCarrotBase : public CSceneObject
{
	friend class CScene;

private:
	std::vector<CSharedPtr<CCarrotilleryProjectile>> mCarrotilleryProjectiles;
	std::vector<CSharedPtr<CCarrotBeamProjectile>> mCarrotBeamProjectiles;

protected:
	CCarrotBase();
	CCarrotBase(const CCarrotBase& Prototype);
	CCarrotBase(CCarrotBase&& Prototype) noexcept;
	virtual ~CCarrotBase();

protected:
	Engine::CSharedPtr<Engine::CColliderOBB2D> mColliderBody;

protected:
	// Root
	Engine::CSharedPtr<Engine::CSceneComponent> mRoot;

	// BossBase
	Engine::CSharedPtr<Engine::CSpriteComponent> mBaseBossRenderPtr;

	// FrontPit(Front)
	Engine::CSharedPtr<Engine::CSpriteComponent> mFrontPitRenderPtr;

	// FrontDirt(Back)
	Engine::CSharedPtr<Engine::CSpriteComponent> mFrontPitDirtRenderPtr;

	// FrontDirt_Idle
	Engine::CSharedPtr<Engine::CSpriteComponent> mFrontDirt_Idle_RenderPtr;

	//Eye
	Engine::CSharedPtr<Engine::CSpriteComponent> mFrontBeam_Eye_RenderPtr;

	Engine::CSharedPtr<Engine::CAudioComponent> mAudio;

protected:
	Engine::CAnimation2D* mAnimation = nullptr;
	Engine::CAnimation2D* mFrontPitAnimation = nullptr;
	Engine::CAnimation2D* mFrontBeamEyeAnimation = nullptr;

protected:
	// 데미지 효과 타이머
	Engine::CGameEngineCooldownTimer mDamageEffectTimer;
	Engine::CGameEngineCooldownTimer mmBeamTimer;
	Engine::CGameEngineCooldownTimer mBossExplosionTimer;

protected:
	std::vector<ECarrotBossState::Type> mVecState;
	size_t	SelectBossStateIndex = 0;
	float mOpcity = 1.0f;

	// 기본정보
protected:
	const int mCarrotHpMax = Client::CCupHeadGameDataBase::DataAcess.CARROT_BOSS_HP;
	int mCarrotHp = 0;


protected:
	float mShrinkTimer = 0.0f;
	float mCropTimer = 0.0f;
	float mAccumulatedSinkDist = 0.0f;

public:
	ECarrotBossState::Type ComputeState();
	void ApplyState(ECarrotBossState::Type state);

public:
	// 현재 프레임의 플레이어 상태
	ECarrotBossState::Type m_State = ECarrotBossState::Type::None;
	// 이전 프레임의 상태
	ECarrotBossState::Type m_PrevState = ECarrotBossState::Type::None;

	int mBeamCount = 0;

	// 빔 공격 관련 추가 변수
	Engine::FVector3D mFixedBeamDir = { 0.0f, -1.0f, 0.0f };
	std::shared_ptr<bool> mSharedBeamHitFlag;

public:

public:
	virtual BOOL Init() override;
	virtual BOOL Init(const char* FileName) override;
	virtual HRESULT PreUpdate(FLOAT DeltaTime) override;
	virtual HRESULT Update(FLOAT DeltaTime) override;
	virtual HRESULT PostUpdate(FLOAT DeltaTime) override;
	virtual HRESULT Collision(FLOAT DeltaTime) override;
	virtual HRESULT PreRender(FLOAT DeltaTime) override;
	virtual HRESULT Render(FLOAT DeltaTime) override;
	virtual HRESULT PostRender(FLOAT DeltaTime) override;

	virtual CCarrotBase* Clone();

public:
	virtual HRESULT SceneDebugRender(FLOAT DeltaTime) override;


public:
	// 충돌 바인딩 함수
	void OnTakingDamageBodyCollisionBegin(const Engine::FVector3D& HitPoint, Engine::CColliderBase* Dest);
	void OnTakingDamageBodyCollisionOverlap(const Engine::FVector3D& HitPoint, Engine::CColliderBase* Dest);
	void OnTakingDamageBodyCollisionEnd(Engine::CColliderBase* Dest);

public:
	// 인트로 애니메이션 확인 변수
	// 인트로 애니메이션이 끝났다면,
	bool mbIsCarrotBoss_Intro_AnimationEnd = false;

	// 앞에 구덩이 튀어나오는 애니메이션이 끝났다면,
	bool mbIsFrontFitAnimationEnd = false;

	// Idle 애니메이션이 끝났다면,
	bool mbIsCarrotBoss_Idle_AnimationEnd = false;

	// Beam_Idle가 끝났다면
	bool mbIsCarrot_Beam_Idle_AnimationEnd = false;

	// Beam이 끝났다면
	bool mbIsCarrot_Beam_AnimationEnd = false;


public:
	// 상태변수
	bool	mbIsStateIdle = false;

public:
	void SetStateIdle(const bool& _State)
	{
		mbIsStateIdle = _State;
	}

	bool GetStateIdle()
	{
		return mbIsStateIdle;
	}


public:
	void CarrotBossHP_Binding();
	void ProcessBossLogic();

public:
	void CreateCarrotilleryProjectile();
	void CreateCarrotBeamProjectile();


public:
	// Intro Animation Notify && End
	void Boss_Intro_Animation_End();
	void Boss_Intro_Animation_Notify();

	// Idle_Beam Animation Notify && End
	void Boss_Idle_Animation_End();
	void Boss_Idle_Animation_Notify();

	// Idle_Beam Animation Notify && End
	void Boss_Beam_Idle_Animation_End();
	void Boss_Beam_Idle_Animation_Notify();

	// Beam Animation Notify && End
	void Boss_Beam_Animation_End();
	void Boss_Beam_Animation_Notify();

	void Boss_Front_Pit_End();
	void Boss_Front_Pit_Notify();
	void Boss_Front_Pit_Start_Notify();

public:
	void TakeDamage(const int& _Damage);
	void BossDestroy(const bool& _Active);

public:
	void CreateBossExplosion(const bool& Active);

	void CarrotilleryProjectilesClear(bool active);
	void CarrotBeamProjectilesClear(bool active);
};
END