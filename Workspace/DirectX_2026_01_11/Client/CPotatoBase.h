#pragma once
#include <Engine/CSceneObject.h>
#include <Engine/CGameEngineCooldownTimer.h>

BEGIN(Client)
namespace EPotatoBossState
{
	enum Type
	{
		None,
		Idle,
		BasicAttack,
		ParryAttack,
		Death,
		End
	};
}
END

BEGIN(Engine)
class CSpriteComponent;
class CAnimation2D;
class CColliderOBB2D;
class CColliderBase;
class CAudioComponent;
END

BEGIN(Client)
class CCupHeadGameDataBase;
END

BEGIN(Client)
class CPotatoBase : public CSceneObject
{
	friend class CScene;

protected:
	CPotatoBase();
	CPotatoBase(const CPotatoBase& Prototype);
	CPotatoBase(CPotatoBase&& Prototype) noexcept;
	virtual ~CPotatoBase();

protected:
	Engine::CSharedPtr<Engine::CColliderOBB2D> mColliderBody;
	Engine::CSharedPtr<Engine::CColliderOBB2D> mTakingDamageBodyface;
	Engine::CSharedPtr<Engine::CColliderOBB2D> mTakingDamageBodyforehead;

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

	// Animation
protected:
	Engine::CAnimation2D* mAnimation = nullptr;
	Engine::CAnimation2D* mFrontPitAnimation = nullptr;

protected:
	Engine::CSharedPtr<Engine::CAudioComponent> mAudio;

protected:
	float mShrinkTimer = 0.0f;
	float mCropTimer = 0.0f;
	float mAccumulatedSinkDist = 0.0f;

protected:
	std::vector<EPotatoBossState::Type> mVecState;
	size_t	SelectBossStateIndex = 0;

	float mOpcity = 1.0f;
public:
	EPotatoBossState::Type ComputeState();
	void ApplyState(EPotatoBossState::Type state);

	// 현재 프레임의 플레이어 상태
	EPotatoBossState::Type m_State = EPotatoBossState::Type::None;
	// 이전 프레임의 상태
	EPotatoBossState::Type m_PrevState = EPotatoBossState::Type::None;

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

	virtual CPotatoBase* Clone();

public:
	virtual HRESULT SceneDebugRender(FLOAT DeltaTime) override;

public:
	void ProcessBossLogic();

	// 상태 변수
protected:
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
	// 인트로 애니메이션이 끝났다면,
	bool mbIsPotatoBoss_Intro_AnimationEnd = false;

	// Idle 애니메이션이 끝났다면,
	bool mbIsPotatoBoss_Idle_AnimationEnd = false;

	// Attack 애니메이션이 끝났다면,
	bool mbIsPotatoBoss_Attack_AnimationEnd = false;

	// 앞에 구덩이 튀어나오는 애니메이션이 끝났다면,
	bool mbIsFrontFitAnimationEnd = false;

public:
	void Boss_Intro_Animation_End();
	void Boss_Intro_Animation_Notify();

	void Boss_Idle_Animation_End();
	void Boss_Idle_Animation_Notify();

	void Boss_Attack_Animation_End();
	void Boss_Attack_Animation_Notify();

	void Boss_Front_Pit_End();
	void Boss_Front_Pit_Notify();
	void Boss_Front_Pit_Start_Notify();

public:
	// Create Bullet
	void Create_PatatoBall();
	void Create_ParryBall();

public:
	void OnTakingDamageBodyfaceCollisionBegin(const Engine::FVector3D& HitPoint, Engine::CColliderBase* Dest);
	void OnTakingDamageBodyfaceCollisionOverlap(const Engine::FVector3D& HitPoint, Engine::CColliderBase* Dest);
	void OnTakingDamageBodyfaceCollisionEnd(Engine::CColliderBase* Dest);

public:
	void OnTakingDamageBodyforeheadCollisionBegin(const Engine::FVector3D& HitPoint, Engine::CColliderBase* Dest);
	void OnTakingDamageBodyforeheadCollisionOverlap(const Engine::FVector3D& HitPoint, Engine::CColliderBase* Dest);
	void OnTakingDamageBodyforeheadCollisionEnd(Engine::CColliderBase* Dest);

private:
	const int mPotatoHpMax = CCupHeadGameDataBase::DataAcess.POTATO_BOSS_HP;
	int mPotatoHp = 0;

	void PotatoBossHP_Binding();

private:
	// 데미지 효과 타이머
	Engine::CGameEngineCooldownTimer mDamageEffectTimer;
	Engine::CGameEngineCooldownTimer mBossExplosionTimer;
public:
	void TakeDamage(const int& _Damage);

private:
	void BossDestroy(const bool& _Active);

public:
	void CreateBossExplosion(const bool& Active);
};
END