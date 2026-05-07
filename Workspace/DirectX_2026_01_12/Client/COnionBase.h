#pragma once

#include <Engine/CGameEngineCooldownTimer.h>
#include <Engine/CSceneObject.h>

BEGIN(Engine)
class CSpriteComponent;
class CAnimation2D;
class CColliderOBB2D;
class CCryLoopEffect;
class CColliderBase;
class CAudioComponent;
END

BEGIN(Client)
namespace EOnionBossState
{
	enum Type
	{
		None,
		CryIntro,
		Cry_start,
		CryLoopAttack,
		CryWait,
		Faint,
		End
	};
}
END

BEGIN(Client)
class CCupHeadGameDataBase;
class COnionTearsProjectile;
END


BEGIN(Client)
class COnionBase : public CSceneObject
{
	friend class CScene;

private:
	std::vector<CSharedPtr<Engine::CSceneObject>> mOnionTearsProjectile;

public:
	// 데미지 효과 타이머
	Engine::CGameEngineCooldownTimer mDamageEffectTimer;
	Engine::CGameEngineCooldownTimer mBossExplosionTimer;

	float mAttackTotalTimer = 0.0f; // 전체 10초 페이즈 동안
	// 공격 간격 쿨다운 타이머
	Engine::CGameEngineCooldownTimer mAttackIntervalTimer;

protected:
	COnionBase();
	COnionBase(const COnionBase& Prototype);
	COnionBase(COnionBase&& Prototype) noexcept;
	virtual ~COnionBase();

protected:
	Engine::CSharedPtr<Engine::CAudioComponent> mAudio;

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

protected:
	Engine::CAnimation2D* mAnimation = nullptr;
	Engine::CAnimation2D* mFrontPitAnimation = nullptr;

protected:
	// 생성된 눈물 이펙트를 관리하기 위한 포인터
	Engine::CSharedPtr<CCryLoopEffect> mLeftCryEffect;
	Engine::CSharedPtr<CCryLoopEffect> mRightCryEffect;

public:
	// 이펙트 생성 (중복 생성 방지 포함)
	void CreateCryLoopEffects();

	// 이펙트 종료 (End 애니메이션 재생 후 삭제)
	void StopCryLoopEffects();

protected:
	std::vector<EOnionBossState::Type> mVecState;
	size_t	SelectBossStateIndex = 0;
	float mOpcity = 1.0f;

protected:
	float mShrinkTimer = 0.0f;
	float mCropTimer = 0.0f;
	float mAccumulatedSinkDist = 0.0f;

public:
	EOnionBossState::Type ComputeState();
	void ApplyState(EOnionBossState::Type state);

public:
	// 현재 프레임의 플레이어 상태
	EOnionBossState::Type m_State = EOnionBossState::Type::None;
	// 이전 프레임의 상태
	EOnionBossState::Type m_PrevState = EOnionBossState::Type::None;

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

	virtual COnionBase* Clone();

public:
	virtual HRESULT SceneDebugRender(FLOAT DeltaTime) override;


public:
	// 인트로 애니메이션이 끝났다면,
	bool mbIsOnionBoss_Intro_AnimationEnd = false;

	// Attack 애니메이션이 끝났다면,
	bool mbIsOnionBoss_Attack_AnimationEnd = false;

	// 앞에 구덩이 튀어나오는 애니메이션이 끝났다면,
	bool mbIsFrontFitAnimationEnd = false;

	// Cry Intro 애니메이션
	bool mbIsOnionBoss_Cry_AnimationEnd = false;

	// Cry Start 애니메이션 
	bool mbIsOnionBoss_Cry_Start_AnimationEnd = false;

	// Cry Loop 애니메이션 
	bool mbIsOnionBoss_Cry_Loop_AnimationEnd = false;

	// Cry Loop 애니메이션 
	bool mbIsOnionBoss_Cry_Wait_AnimationEnd = false;

protected:
	const int mOnionHpMax = CCupHeadGameDataBase::DataAcess.ONION_BOSS_HP;
	int mOnionHp = 0;

protected:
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
	// 구덩이 애니메이션 인트로
	void Boss_Intro_Animation_End();
	void Boss_Intro_Animation_Notify();

	void Boss_Front_Pit_End();
	void Boss_Front_Pit_Notify();
	void Boss_Front_Pit_Start_Notify();

	void Boss_CryIntro_AnimationEnd();
	void Boss_CryIntro_Animation_Notify();

	void Boss_CryStart_AnimationEnd();
	void Boss_CryStart_Animation_Notify();

	void Boss_CryLoop_AnimationEnd();
	void Boss_CryLoop_Animation_Notify();

	void Boss_CryWait_AnimationEnd();
	void Boss_CryWait_Animation_Notify();

public:
	void CreateCryLoopRightEffect();
	void CreateCryLoopLeftEffect();

public:
	void CreateOnionTearsProjectile();
	// 눈물 공격 클리어
	void OnionTearsProjectilesClear(bool active);

public:
	void OnionBossHP_Binding();

public:
	void TakeDamage(const int& _Damage);
	void BossDestroy(const bool& _Active);

public:
	void ProcessBossLogic();

public:
	void OnTakingDamageBodyCollisionBegin(const Engine::FVector3D& HitPoint, Engine::CColliderBase* Dest);
	void OnTakingDamageBodyCollisionOverlap(const Engine::FVector3D& HitPoint, Engine::CColliderBase* Dest);
	void OnTakingDamageBodyCollisionEnd(Engine::CColliderBase* Dest);

public:
	void CreateBossExplosion(const bool& Active);
};
END