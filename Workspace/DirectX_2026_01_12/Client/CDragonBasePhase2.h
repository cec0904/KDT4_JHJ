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
namespace EDragonPhase2
{
	enum Type
	{
		None,
		Pass,
		Smoke,
		FireSmoke,
		End
	};
}
END

BEGIN(Client)
class CDragonBasePhase2 : public CSceneObject
{
	friend class CScene;

protected:
	CDragonBasePhase2();
	CDragonBasePhase2(const CDragonBasePhase2& Prototype);
	CDragonBasePhase2(CDragonBasePhase2&& Prototype) noexcept;
	virtual ~CDragonBasePhase2();

protected:
	Engine::CSharedPtr<Engine::CAudioComponent> mAudio;

protected:
	Engine::CSharedPtr<Engine::CColliderOBB2D> mColliderBody;
	Engine::CSharedPtr<Engine::CColliderOBB2D> mTongueCollisonBody;
	Engine::CSharedPtr<Engine::CColliderOBB2D> mSmokeBody;

protected:
	// 기준점
	Engine::CSharedPtr<Engine::CSceneComponent> mRoot;

	// 대쉬
	Engine::CSharedPtr<Engine::CSpriteComponent> mDashRenderPtr;

	// 본체
	Engine::CSharedPtr<Engine::CSpriteComponent> mBodyRenderPtr;

	// 혀
	Engine::CSharedPtr<Engine::CSpriteComponent> mTongueRenderPtr;


	// 연기 && 불 렌더러
	Engine::CSharedPtr<Engine::CSpriteComponent> mSmoke_and_Fire_RendererPtr;

protected:
	Engine::CAnimation2D* mDashAnimation = nullptr;
	Engine::CAnimation2D* mBodyAnimation = nullptr;
	Engine::CAnimation2D* mTongueAnimation = nullptr;
	Engine::CAnimation2D* mSmoke_and_Fire_Animation = nullptr;

	std::unique_ptr<Engine::CStateManager> mStateManager;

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
	virtual CDragonBasePhase2* Clone();

public:
	virtual HRESULT SceneDebugRender(FLOAT DeltaTime) override;

	void StateManagerBeginPlay();
	void SetState(const std::string& strState);

	// 함수객체
public:
	// Dash FSM
	void OnDashEnter();
	void OnDashUpdate(const FLOAT& DeltaTime);
	void OnDashExit();

	// Loop FSM
	void OnIntro_Loop_Enter();
	void OnIntro_Loop_Update(const FLOAT& DeltaTime);
	void OnIntro_Loop_Exit();

	/// <summary>
	/// Intro FSM
	/// </summary>
	void OnIntro_Enter();
	void OnIntro_Update(const FLOAT& DeltaTime);
	void OnIntro_Exit();


	void OnIdle_Enter();
	void OnIdle_Update(const FLOAT& DeltaTime);
	void OnIdle_Exit();

	/// <summary>
	/// Tongue_Intro FSM
	/// </summary>
	void OnTongue_Intro_Enter();
	void OnTongue_Intro_Update(const FLOAT& DeltaTime);
	void OnTongue_Intro_Exit();



public:
	/// <summary>
	/// Smoke_And_Fire FSM
	/// </summary>
	void OnSmoke_Intro_Enter();
	void OnSmoke_Intro_Update(const FLOAT& DeltaTime);
	void OnSmoke_Intro_Exit();

	void OnSmoke_Loop_Enter();
	void OnSmoke_Loop_Update(const FLOAT& DeltaTime);
	void OnSmoke_Loop_Exit();

	void OnSmoke_Outro_Enter();
	void OnSmoke_Outro_Update(const FLOAT& DeltaTime);
	void OnSmoke_Outro_Exit();

public:
	void OnFire_Intro_Enter();
	void OnFire_Intro_Update(const FLOAT& DeltaTime);
	void OnFire_Intro_Exit();

	void OnFire_Loop_Enter();
	void OnFire_Loop_Update(const FLOAT& DeltaTime);
	void OnFire_Loop_Exit();

	void OnFire_Outro_Enter();
	void OnFire_Outro_Update(const FLOAT& DeltaTime);
	void OnFire_Outro_Exit();

	void OnDeath_Enter();
	void OnDeath_Update(const FLOAT& DeltaTime);
	void OnDeath_Exit();

	bool mIsSmokeActive = false;

public:
	Engine::CGameEngineCooldownTimer mSmoke_and_Fire_ActiveTimer;
	Engine::CGameEngineCooldownTimer mSmokeLoopTimer;
	Engine::CGameEngineCooldownTimer mFireLoopTimer;


public:
	/// <summary>
	/// 드래곤 페이지2의 최대체력의 값을 기본 Active체력에 할당하는 멤버함수
	/// </summary>
	void DragonPhase2HP_Binding();

	/// <summary>
	/// 드래곤 페이지2의 체력
	/// </summary>
	const int mDragonPhase2HpMax = CCupHeadGameDataBase::DataAcess.DRAGON_PHASE2_HP;
	int mDragonPhase2Hp = 0;

	/// <summary>
	/// 드래곤 페이지1의 투명도
	/// </summary>
	float mOpacity = 1.0f;

protected:
	Engine::CGameEngineCooldownTimer mDamageEffectTimer;
	Engine::CGameEngineCooldownTimer mBossExplosionTimer;
	Engine::CGameEngineCooldownTimer mChageSceneTimer;

	void TakeDamage(const int& _Damage);

public:
	void OnDragonPhase2CollisionBegin(const Engine::FVector3D& HitPoint, Engine::CColliderBase* Dest);
	void OnDragonPhase2CollisionOverLap(const Engine::FVector3D& HitPoint, Engine::CColliderBase* Dest);
	void OnDragonPhase2CollisionEnd(Engine::CColliderBase* Dest);

public:
	void CreateBossExplosion(const bool& Active);

public:
	// [추가] 불꽃놀이 생성 타이머
	Engine::CGameEngineCooldownTimer mFireWorkSpawnTimer;

	// [추가] 관리용 벡터
	std::vector<Engine::CSharedPtr<Engine::CSceneObject>> mFireWorkList;

	// [추가] 리더가 이미 생성되었는지 체크
	bool mIsLeaderSpawned = false;

	// [추가] 관리 함수
	void UpdateFireWorks(float DeltaTime);
	void ClearAllFireWorks();
	void AddSoundInit();


};
END