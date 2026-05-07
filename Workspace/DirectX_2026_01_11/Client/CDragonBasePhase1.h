#pragma once
#include <Engine/CSceneObject.h>
#include <Engine/CGameEngineCooldownTimer.h>

#include "CCupHeadGameDataBase.h"
#include "Client_Defines.h"

BEGIN(Engine)
class CGameEngineCooldownTimer;
class CSpriteComponent;
class CAnimation2D;
class CColliderBase;
class CColliderOBB2D;
class CStateManager;
class CAudioComponent;
END

BEGIN(Client)
namespace EDragonPhase1
{
	enum Type
	{
		Intro,
		Idle,
		Faint,
		End
	};
}
END

BEGIN(Client)
class CDragonBasePhase1 : public CSceneObject
{
	friend class CScene;

protected:
	CDragonBasePhase1();
	CDragonBasePhase1(const CDragonBasePhase1& Prototype);
	CDragonBasePhase1(CDragonBasePhase1&& Prototype) noexcept;
	virtual ~CDragonBasePhase1();

protected:
	/// <summary>
	/// 생성된 메테오를 관리하는 벡터
	/// </summary>
	std::vector<Engine::CSharedPtr<Engine::CSceneObject>> mMeteors;

	/// <summary>
	/// 생성된 DragonPeashots를 관리하는 벡터
	/// </summary>
	std::vector<Engine::CSharedPtr<Engine::CSceneObject>> mPeashots;

protected:
	Engine::CGameEngineCooldownTimer mDamageEffectTimer;
	void TakeDamage(const int& _Damage);

protected:
	Engine::CSharedPtr<Engine::CAudioComponent> mAudio;

protected:
	// Root
	Engine::CSharedPtr<Engine::CSceneComponent> mRoot;

	// SpriteRender
	Engine::CSharedPtr<Engine::CSpriteComponent> mBaseBossRenderPtr;

	// Eye
protected:
	Engine::CSharedPtr<Engine::CSpriteComponent> mEyeEffectRender;

protected:
	Engine::CSharedPtr<Engine::CColliderOBB2D> mColliderBody;

protected:
	std::unique_ptr<Engine::CStateManager> mStateManager;

	class Engine::CAnimation2D* mAnimation = nullptr;
	class Engine::CAnimation2D* mEyeEffectAnim = nullptr;

public:
	virtual BOOL Init() override;
	virtual BOOL Init(const char* FileName) override;

public:
	virtual HRESULT PreUpdate(FLOAT DeltaTime) override;
	virtual HRESULT Update(FLOAT DeltaTime) override;
	virtual HRESULT PostUpdate(FLOAT DeltaTime) override;

public:
	virtual HRESULT PreRender(FLOAT DeltaTime) override;
	virtual HRESULT Render(FLOAT DeltaTime) override;
	virtual HRESULT PostRender(FLOAT DeltaTime) override;

public:
	virtual CDragonBasePhase1* Clone();

public:
	virtual HRESULT SceneDebugRender(FLOAT DeltaTime) override;

public:
	/// <summary>
	/// 드래곤 페이지1의 체력
	/// </summary>
	const int mDragonPhase1HpMax = CCupHeadGameDataBase::DataAcess.DRAGON_PHASE1_HP;
	int mDragonPhase1Hp = 0;

	/// <summary>
	/// 드래곤 페이지1의 투명도
	/// </summary>
	float mOpacity = 1.0f;

public:
	/// <summary>
	/// 메테오 횟수
	/// </summary>
	// 최대 몇 번 쏠 것인지 (예: 3발)
	int mMaxMeteorCount = CCupHeadGameDataBase::DataAcess.mMaxMeteorCount; 
	// 현재 몇 번 쐈는지
	int mMeteorCount = 0;      

public:
	/// <summary>
	/// 드래곤 페이지1의 최대체력의 값을 기본 Active체력에 할당하는 멤버함수
	/// </summary>
	void DragonPhase1HP_Binding();

public:

	void StateManagerBeginPlay();

	//Collision
public:
	void OnDragonPhase1CollisionBegin(const Engine::FVector3D& HitPoint, Engine::CColliderBase* Dest);
	void OnDragonPhase1CollisionOverLap(const Engine::FVector3D& HitPoint, Engine::CColliderBase* Dest);
	void OnDragonPhase1CollisionEnd(Engine::CColliderBase* Dest);

	// FSM
public:
	// Intro
	void OnIntroEnter();
	void OnIntroUpdate(const FLOAT DeltaTime);
	void OnIntroExit();

	// Idle
	void OnIdleEnter();
	void OnIdleUpdate(const FLOAT DeltaTime);
	void OnIdleExit();

	void OnAttackIntroEnter();
	void OnAttackIntroUpdate(const FLOAT DeltaTime);
	void OnAttackIntroExit();

	void OnAttackLoopEnter();
	void OnAttackLoopUpdate(const FLOAT DeltaTime);
	void OnAttackLoopExit();

	void OnAttackShootEnter();
	void OnAttackShootUpdate(const FLOAT DeltaTime);
	void OnAttackShootExit();

	void OnAttackLollBackEnter();
	void OnAttackLollBackUpdate(const FLOAT DeltaTime);
	void OnAttackLollBackExit();

	void OnAttackOutroEnter();
	void OnAttackOutroUpdate(const FLOAT DeltaTime);
	void OnAttackOutroExit();

	void OnPeashotAttackIntroEnter();
	void OnPeashotAttackIntroUpdate(const FLOAT DeltaTime);
	void OnPeashotAttackIntroExit();

	void OnPeashotAttackShootEnter();
	void OnPeashotAttackShootUpdate(const FLOAT DeltaTime);
	void OnPeashotAttackShootExit();

	void OnPeashotAttackOutroEnter();
	void OnPeashotAttackOutroUpdate(const FLOAT DeltaTime);
	void OnPeashotAttackOutroExit();

	// 사망(페이즈 전환) 상태 함수
	void OnRunAwayEnter();
	void OnRunAwayUpdate(const FLOAT DeltaTime);
	void OnRunAwayExit();

public:
	/// <summary>
	/// 메테오 생성 함수
	/// </summary>
	void CreateMeteo();


	/// <summary>
	/// 관리 중인 메테오들을 모두 제거하는 함수
	/// </summary>
	void ClearMeteors();

	void CreatePeashotBullet();
	Engine::FVector3D m_FixedAttackDir = { -1.0f, 0.0f, 0.0f };

	/// <summary>
	/// 관리 중인 Peashot들을 모두 제거하는 함수
	/// </summary>
	void ClearPeashots();

	/// <summary>
	/// 해당 프레임에 호출하는 함수
	/// </summary>
	void OnMeteoShootNotify();

	void OnPeashotShootNotify();

	// 연발 공격용 타이머 및 카운트
	Engine::CGameEngineCooldownTimer mPeashotFireTimer;
	int mPeashotBurstCount = 0;

	// 퇴장 함수
public:
	bool mIsRunAwayComplete = false;
	bool IsRunAwayFinished();

protected:
	std::shared_ptr<bool> mSharedBeamHitFlag;

};
END

