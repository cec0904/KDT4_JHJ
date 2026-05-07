#include "pch.h"
#include <Engine/CScene.h>

#include "CSceneManager.h"

#include "CBossExplosion.h"

#include "CDragonBasePhase2.h"

USINGNAMESPACE(Engine)
USINGNAMESPACE(Client)

Client::CDragonBasePhase2::CDragonBasePhase2()
	: CSceneObject()
{

}

Client::CDragonBasePhase2::CDragonBasePhase2(const CDragonBasePhase2& Prototype)
	: CSceneObject(Prototype)
{

}

Client::CDragonBasePhase2::CDragonBasePhase2(CDragonBasePhase2&& Prototype) noexcept
	: CSceneObject(Prototype)
{

}

Client::CDragonBasePhase2::~CDragonBasePhase2()
{

}

BOOL CDragonBasePhase2::Init()
{
	CSceneObject::Init();

	mRoot = CreateComponent<Engine::CSceneComponent>();
	SetRootComponent(mRoot);

	mDashRenderPtr = CreateComponent<Engine::CSpriteComponent>();
	mBodyRenderPtr = CreateComponent<Engine::CSpriteComponent>();
	mTongueRenderPtr = CreateComponent<Engine::CSpriteComponent>();
	mSmoke_and_Fire_RendererPtr = CreateComponent<Engine::CSpriteComponent>();

	mDashRenderPtr->SetTexture("Tex_GreenBox", TEXT("Texture\\DebugImage\\GreenBox.png"));
	mDashRenderPtr->SetZOrder(Engine::DragonZorder::DragonDash);
	mDashRenderPtr->SetPivot({ 0.5f, 0.5f });

	mBodyRenderPtr->SetTexture("Tex_GreenBox", TEXT("Texture\\DebugImage\\GreenBox.png"));
	mBodyRenderPtr->SetZOrder(Engine::DragonZorder::Dragon);
	mBodyRenderPtr->SetEnable(FALSE);
	mBodyRenderPtr->SetPivot({ 0.5f, 0.5f });

	mTongueRenderPtr->SetTexture("Tex_GreenBox", TEXT("Texture\\DebugImage\\GreenBox.png"));
	mTongueRenderPtr->SetZOrder(Engine::DragonZorder::Tongue);
	mTongueRenderPtr->SetEnable(FALSE);
	mTongueRenderPtr->SetPivot({ 0.5f, 0.5f });

	mSmoke_and_Fire_RendererPtr->SetTexture("Tex_GreenBox", TEXT("Texture\\DebugImage\\GreenBox.png"));
	mSmoke_and_Fire_RendererPtr->SetZOrder(Engine::DragonZorder::Fire_And_Smoke);
	mSmoke_and_Fire_RendererPtr->SetEnable(FALSE);
	mSmoke_and_Fire_RendererPtr->SetPivot({ 0.5f, 0.5f });
	mSmoke_and_Fire_RendererPtr->SetRelativePos({ 135.0f, 265.0f, 0.0f });

	mRoot->AddChild(mDashRenderPtr);
	mRoot->AddChild(mBodyRenderPtr);
	mRoot->AddChild(mTongueRenderPtr);
	mRoot->AddChild(mSmoke_and_Fire_RendererPtr);

	

	mDashAnimation = mDashRenderPtr->CreateAnimation2D<Engine::CAnimation2D>();
	mDashAnimation->AddSequence("Dragon_Ph2_Dash", 1.0f, 1.0f, true, false);

	mBodyAnimation = mBodyRenderPtr->CreateAnimation2D<Engine::CAnimation2D>();
	mBodyAnimation->AddSequence("Dragon_Ph2_Intro_Loop", 1.0f, 1.0f, true, false);
	mBodyAnimation->AddSequence("Dragon_Ph2_Intro", 1.0f, 1.0f, false, false);
	mBodyAnimation->AddSequence("Dragon_Ph2_idle", 1.0f, 1.0f, true, false);
	mBodyAnimation->AddSequence("Dragon_Ph2_Death", 1.0f, 1.0f, true, false);

	mTongueAnimation = mTongueRenderPtr->CreateAnimation2D<Engine::CAnimation2D>();
	mTongueAnimation->AddSequence("Dragon_Ph2_Tounge_Intro", 1.0f, 1.0f, false, false);
	mTongueAnimation->AddSequence("Dragon_Ph2_Tounge_Intro_Loop", 0.3f, 1.0f, true, false);

	mSmoke_and_Fire_Animation = mSmoke_and_Fire_RendererPtr->CreateAnimation2D<Engine::CAnimation2D>();
	mSmoke_and_Fire_Animation->AddSequence("Object_FireSmoke_Intro", 0.5f, 1.0f, true, false);
	mSmoke_and_Fire_Animation->AddSequence("Object_FireSmoke_Loop", 0.5f, 1.0f, true, false);
	mSmoke_and_Fire_Animation->AddSequence("Object_FireSmoke_Outro", 0.5f, 1.0f, true, false);

	mSmoke_and_Fire_Animation->AddSequence("Object_Fire_Intro", 0.5f, 1.0f, true, false);
	mSmoke_and_Fire_Animation->AddSequence("Object_Fire_Loop", 0.5f, 1.0f, true, false);
	mSmoke_and_Fire_Animation->AddSequence("Object_Fire_Outro", 0.5f, 1.0f, true, false);

	mTongueRenderPtr->SetAutoSize();
	mDashRenderPtr->SetAutoSize();
	mBodyRenderPtr->SetAutoSize();
	mSmoke_and_Fire_RendererPtr->SetAutoSize();

	mColliderBody = CreateComponent<Engine::CColliderOBB2D>();
	mColliderBody->SetEnable(FALSE);

	mSmokeBody = CreateComponent<Engine::CColliderOBB2D>();
	mSmokeBody->SetEnable(FALSE);

	mTongueCollisonBody = CreateComponent<Engine::CColliderOBB2D>();
	mTongueCollisonBody->SetEnable(FALSE);

	// 몸체에 바디를 붙여준다.
	mRoot->AddChild(mColliderBody);
	mColliderBody->SetBoxSize(100.0f, 500.0f);
	mColliderBody->SetZOrder(Engine::DragonZorder::Debug);
	mColliderBody->SetRelativePos({-75.0f, 0.0f});

	// 불 연기에 바디를 붙여준다.
	mRoot->AddChild(mSmokeBody);
	mSmokeBody->SetBoxSize(100.0f, 220.0f);
	mSmokeBody->SetZOrder(Engine::DragonZorder::Debug);
	mSmokeBody->SetRelativePos(120.0f, 90.0f);


	mColliderBody->SetCollisionProfile("DragonDamageBody");
	mSmokeBody->SetCollisionProfile("FireSmokeCollider");


	{
		CDragonBasePhase2::DragonPhase2HP_Binding();
	}

	{
		mColliderBody->SetCollisionBeginFunc<CDragonBasePhase2>(this, &CDragonBasePhase2::OnDragonPhase2CollisionBegin);
		mColliderBody->SetCollisionOverlapFunc<CDragonBasePhase2>(this, &CDragonBasePhase2::OnDragonPhase2CollisionOverLap);
		mColliderBody->SetCollisionEndFunc<CDragonBasePhase2>(this, &CDragonBasePhase2::OnDragonPhase2CollisionEnd);
	}

	{
		mDamageEffectTimer.TimerInit(CCupHeadGameDataBase::DataAcess.DAMAGE_EFFECT_DURATION);
	}

	mFireWorkSpawnTimer.TimerInit(1.5f);
	mFireWorkSpawnTimer.mAccTimer = 1.5f;
	mIsLeaderSpawned = false;
	mFireWorkList.clear();

	CDragonBasePhase2::AddSoundInit();
	CDragonBasePhase2::StateManagerBeginPlay();

	return TRUE;
}

void CDragonBasePhase2::AddSoundInit()
{
	mAudio = CreateComponent<Engine::CAudioComponent>();

	mAudio->AddSound("Dragon_Dash", "dragon_dash");
	mAudio->AddSound("Dragon_Left_Dragon_Intro", "dragon_left_dragon_intro");
	mAudio->AddSound("Dragon_Left_Dragon_Tongue_Intro", "dragon_left_dragon_tongue_intro");

	mAudio->AddSound("Dragon_Left_Dragon_Smoke_Start", "dragon_left_dragon_smoke_start");
	mAudio->AddSound("Dragon_Left_Dragon_Smoke_Loop", "dragon_left_dragon_smoke_loop");
	mAudio->AddSound("Dragon_Left_Dragon_Smoke_End", "dragon_left_dragon_smoke_end");

	mAudio->AddSound("Dragon_Left_Dragon_Fire_Start", "dragon_left_dragon_fire_start");
	mAudio->AddSound("Dragon_Left_Dragon_Fire_Loop", "dragon_left_dragon_fire_loop");
	mAudio->AddSound("Dragon_Left_Dragon_Fire_End", "dragon_left_dragon_fire_end");
}

void CDragonBasePhase2::StateManagerBeginPlay()
{
	mStateManager = std::make_unique<Engine::CStateManager>();

	// Dash 상태 등록
	mStateManager->CreateState("Dash")
		->SetEnter(std::bind(&CDragonBasePhase2::OnDashEnter, this))
		->SetUpdate(std::bind(&CDragonBasePhase2::OnDashUpdate, this, std::placeholders::_1))
		->SetExit(std::bind(&CDragonBasePhase2::OnDashExit, this));

	mStateManager->CreateState("Intro_Loop")
		->SetEnter(std::bind(&CDragonBasePhase2::OnIntro_Loop_Enter, this))
		->SetUpdate(std::bind(&CDragonBasePhase2::OnIntro_Loop_Update, this, std::placeholders::_1))
		->SetExit(std::bind(&CDragonBasePhase2::OnIntro_Loop_Exit, this));

	mStateManager->CreateState("Intro")
		->SetEnter(std::bind(&CDragonBasePhase2::OnIntro_Enter, this))
		->SetUpdate(std::bind(&CDragonBasePhase2::OnIntro_Update, this, std::placeholders::_1))
		->SetExit(std::bind(&CDragonBasePhase2::OnIntro_Exit, this));

	mStateManager->CreateState("Idle")
		->SetEnter(std::bind(&CDragonBasePhase2::OnIdle_Enter, this))
		->SetUpdate(std::bind(&CDragonBasePhase2::OnIdle_Update, this, std::placeholders::_1))
		->SetExit(std::bind(&CDragonBasePhase2::OnIdle_Exit, this));

	mStateManager->CreateState("Tongue_Intro")
		->SetEnter(std::bind(&CDragonBasePhase2::OnTongue_Intro_Enter, this))
		->SetUpdate(std::bind(&CDragonBasePhase2::OnTongue_Intro_Update, this, std::placeholders::_1))
		->SetExit(std::bind(&CDragonBasePhase2::OnTongue_Intro_Exit, this));

	mStateManager->CreateState("SmokeIntro")
		->SetEnter(std::bind(&CDragonBasePhase2::OnSmoke_Intro_Enter, this))
		->SetUpdate(std::bind(&CDragonBasePhase2::OnSmoke_Intro_Update, this, std::placeholders::_1))
		->SetExit(std::bind(&CDragonBasePhase2::OnSmoke_Intro_Exit, this));

	mStateManager->CreateState("SmokeLoop")
		->SetEnter(std::bind(&CDragonBasePhase2::OnSmoke_Loop_Enter, this))
		->SetUpdate(std::bind(&CDragonBasePhase2::OnSmoke_Loop_Update, this, std::placeholders::_1))
		->SetExit(std::bind(&CDragonBasePhase2::OnSmoke_Loop_Exit, this));

	mStateManager->CreateState("SmokeOutro")
		->SetEnter(std::bind(&CDragonBasePhase2::OnSmoke_Outro_Enter, this))
		->SetUpdate(std::bind(&CDragonBasePhase2::OnSmoke_Outro_Update, this, std::placeholders::_1))
		->SetExit(std::bind(&CDragonBasePhase2::OnSmoke_Outro_Exit, this));

	mStateManager->CreateState("FireIntro")
		->SetEnter(std::bind(&CDragonBasePhase2::OnFire_Intro_Enter, this))
		->SetUpdate(std::bind(&CDragonBasePhase2::OnFire_Intro_Update, this, std::placeholders::_1))
		->SetExit(std::bind(&CDragonBasePhase2::OnFire_Intro_Exit, this));

	mStateManager->CreateState("FireLoop")
		->SetEnter(std::bind(&CDragonBasePhase2::OnFire_Loop_Enter, this))
		->SetUpdate(std::bind(&CDragonBasePhase2::OnFire_Loop_Update, this, std::placeholders::_1))
		->SetExit(std::bind(&CDragonBasePhase2::OnFire_Loop_Exit, this));

	mStateManager->CreateState("FireOutro")
		->SetEnter(std::bind(&CDragonBasePhase2::OnFire_Outro_Enter, this))
		->SetUpdate(std::bind(&CDragonBasePhase2::OnFire_Outro_Update, this, std::placeholders::_1))
		->SetExit(std::bind(&CDragonBasePhase2::OnFire_Outro_Exit, this));

	mStateManager->CreateState("Faint")
		->SetEnter(std::bind(&CDragonBasePhase2::OnDeath_Enter, this))
		->SetUpdate(std::bind(&CDragonBasePhase2::OnDeath_Update, this, std::placeholders::_1))
		->SetExit(std::bind(&CDragonBasePhase2::OnDeath_Exit, this));
}

void CDragonBasePhase2::SetState(const std::string& strState)
{
	if (mStateManager != nullptr)
	{
		mStateManager->ChangeState(strState);
	}
}

BOOL CDragonBasePhase2::Init(const char* FileName)
{
	CSceneObject::Init(FileName);

	return TRUE;
}

HRESULT CDragonBasePhase2::PreUpdate(FLOAT DeltaTime)
{
	CSceneObject::PreUpdate(DeltaTime);

	mDashRenderPtr->SetOpacity(mOpacity);
	mBodyRenderPtr->SetOpacity(mOpacity);
	mTongueRenderPtr->SetOpacity(mOpacity);

	// CoolDownTimer 돌려주고,
	mDamageEffectTimer.UpdateTime(DeltaTime);

	if (mDamageEffectTimer.IsReadyTime())
	{
		mBodyRenderPtr->SetTint(1.0f, 1.0f, 1.0f);  // 기본 색상
		mBodyRenderPtr->SetOpacity(1.0f);            // 완전 불투명
	}

	return S_OK;
}

HRESULT CDragonBasePhase2::Update(FLOAT DeltaTime)
{
	CSceneObject::Update(DeltaTime);

	if (mStateManager)
	{
		mStateManager->Update(DeltaTime);
	}

	std::string strState = mStateManager->GetCurrentStateName();
	if (strState != "Dash" &&
		strState != "Intro_Loop" &&
		strState != "Intro" &&
		strState != "Tongue_Intro" &&
		strState != "Faint")
	{
		if (mDragonPhase2Hp > 0)
		{
			UpdateFireWorks(DeltaTime);
		}
	}

	return S_OK;
}

HRESULT CDragonBasePhase2::PostUpdate(FLOAT DeltaTime)
{
	CSceneObject::PostUpdate(DeltaTime);

	return S_OK;
}

HRESULT CDragonBasePhase2::PreRender(FLOAT DeltaTime)
{
	CSceneObject::PreRender(DeltaTime);

	return S_OK;
}

HRESULT CDragonBasePhase2::Render(FLOAT DeltaTime)
{
	CSceneObject::Render(DeltaTime);

	return S_OK;
}

HRESULT CDragonBasePhase2::PostRender(FLOAT DeltaTime)
{
	CSceneObject::PostRender(DeltaTime);

	return S_OK;
}

HRESULT CDragonBasePhase2::SceneDebugRender(FLOAT DeltaTime)
{
	CSceneObject::PostRender(DeltaTime);

#ifdef _DEBUG
	ImGui::Begin("DragonPhase2");
	ImGui::SliderFloat("Opacity", &mOpacity, 0.0f, 1.0f);
	ImGui::Text("HPMax :  %d", mDragonPhase2HpMax);
	ImGui::Text("HP :  %d", mDragonPhase2Hp);
	ImGui::End();
#endif // _DEBUG

	return S_OK;
}

CDragonBasePhase2* CDragonBasePhase2::Clone()
{
	return new CDragonBasePhase2(*this);
}

void CDragonBasePhase2::OnDashEnter()
{
	mDashRenderPtr->SetEnable(TRUE);
	mBodyRenderPtr->SetEnable(FALSE);
	mTongueRenderPtr->SetEnable(FALSE);

	mColliderBody->SetEnable(FALSE);
	mSmokeBody->SetEnable(FALSE);

	mDashAnimation->ChangeAnimation("Dragon_Ph2_Dash");
	//ASSET_MGR->GetSoundManager()->Play("dragon_dash");

	mAudio->Play("Dragon_Dash");
}

void CDragonBasePhase2::OnDashUpdate(const FLOAT& DeltaTime)
{
	this->AddWorldPos(Engine::FVector3D::Left * 300.0f * DeltaTime);

	if (this->GetWorldPosition().x <= -1000.0f)
	{
		mStateManager->ChangeState("Intro_Loop");
	}

}

void CDragonBasePhase2::OnDashExit()
{
	this->SetWorldPos({ -1000.f, -100.0f });
	mDashRenderPtr->SetEnable(FALSE);
	//ASSET_MGR->GetSoundManager()->Stop("dragon_dash");

	mAudio->Stop("Dragon_Dash");
}

void CDragonBasePhase2::OnIntro_Loop_Enter()
{
	mBodyAnimation->ChangeAnimation("Dragon_Ph2_Intro_Loop");
	mBodyRenderPtr->SetEnable(TRUE);

	//ASSET_MGR->GetSoundManager()->Play("dragon_left_dragon_intro");

	mAudio->Play("Dragon_Left_Dragon_Intro");
}

void CDragonBasePhase2::OnIntro_Loop_Update(const FLOAT& DeltaTime)
{
	// 1. 일단 오른쪽으로 이동시킵니다. (조건문 밖에서!)
	this->AddWorldPos(Engine::FVector3D::Right * 300.0f * DeltaTime);

	// 2. 목표 지점(-500)에 도달했는지 확인합니다.
	if (this->GetWorldPosition().x >= -500.0f)
	{
		// 위치를 정확히 -500으로 고정 (오차 방지)
		Engine::FVector3D pos = this->GetWorldPosition();
		pos.x = -500.0f;
		this->SetWorldPos(pos);

		mStateManager->ChangeState("Intro");
	}
}

void CDragonBasePhase2::OnIntro_Loop_Exit()
{
	mColliderBody->SetEnable(TRUE);
	//ASSET_MGR->GetSoundManager()->Stop("dragon_left_dragon_intro");

	mAudio->Stop("Dragon_Left_Dragon_Intro");
}

void CDragonBasePhase2::OnIntro_Enter()
{
	// 보스 인트로 해주고,
	mBodyAnimation->ChangeAnimation("Dragon_Ph2_Intro");

	
}

void CDragonBasePhase2::OnIntro_Update(const FLOAT& DeltaTime)
{
	// "Dragon_Ph2_Intro" 애니메이션이 
	if (mBodyAnimation->IsAnimationJustFinished("Dragon_Ph2_Intro"))
	{
		// Tongue_Intro로 간다. 끝나면, "Tongue_Intro" 로 간다.
		mStateManager->ChangeState("Tongue_Intro");
	}
}

void CDragonBasePhase2::OnIntro_Exit()
{
	// 이 FSM이 끝나고 빠져나올때
	// 1. 혀 렌더 활성화
	mTongueRenderPtr->SetEnable(TRUE);
	// 2. 위치 잡아준다.
	mTongueRenderPtr->SetRelativePos({ 708.0f, -180.0f, 0.0f });
}

void CDragonBasePhase2::OnTongue_Intro_Enter()
{
	// "Dragon_Ph2_Tounge_Intro" 이 애니메이션으로 바꿔주고
	mTongueAnimation->ChangeAnimation("Dragon_Ph2_Tounge_Intro");

	//ASSET_MGR->GetSoundManager()->Play("dragon_left_dragon_tongue_intro");
	mAudio->Play("Dragon_Left_Dragon_Tongue_Intro");

	// "Idle" 상태로 이동
	mStateManager->ChangeState("Idle");

}

void CDragonBasePhase2::OnTongue_Intro_Update(const FLOAT& DeltaTime)
{
	
}

void CDragonBasePhase2::OnTongue_Intro_Exit()
{
	//ASSET_MGR->GetSoundManager()->Stop("dragon_left_dragon_tongue_intro");
	mAudio->Stop("Dragon_Left_Dragon_Tongue_Intro");
}

void CDragonBasePhase2::OnIdle_Enter()
{
	// 이거로 바꿔주고,
	mBodyAnimation->ChangeAnimation("Dragon_Ph2_idle");
	// 또한 mTongueAnimation을 Loop로 바꿔준다.

	mTongueAnimation->ChangeAnimation("Dragon_Ph2_Tounge_Intro_Loop");

	mSmoke_and_Fire_ActiveTimer.TimerInit(1.0f);

	

}

void CDragonBasePhase2::OnIdle_Update(const FLOAT& DeltaTime)
{
	// 여기서 로직처리

	// 1순위 (피 체크)

	if (mDragonPhase2Hp <= 0)
	{
		mStateManager->ChangeState("Faint");
	}

	// 살아있을 때만 생성 및 관리
	/*if (mDragonPhase2Hp > 0) 
	{
		UpdateFireWorks(DeltaTime);
	}*/

	mSmoke_and_Fire_ActiveTimer.UpdateTime(DeltaTime);

	if (mSmoke_and_Fire_ActiveTimer.IsReadyTime() == true)
	{
		size_t SmokeAndFireStateIndex = Engine::CGameEngineRandom::MainRandom.RandomInt(2, 3);

		switch (SmokeAndFireStateIndex)
		{
		case EDragonPhase2::Type::Smoke:
		{
			// 인덱스 값이 2이 들어오면 "SmokeIntro" 로  전환
			mStateManager->ChangeState("SmokeIntro");

			break;
		}
		case EDragonPhase2::Type::FireSmoke:
		{
			mStateManager->ChangeState("FireIntro");

			break;
		}
		default:
			break;
		}
	}
}

void CDragonBasePhase2::OnIdle_Exit()
{

}

void CDragonBasePhase2::OnDeath_Enter()
{
	// 여기서 Death 애니메이션을 실시한다.
	mBodyAnimation->ChangeAnimation("Dragon_Ph2_Death");
	mBossExplosionTimer.TimerInit(CCupHeadGameDataBase::DataAcess.BOSS_EXPLOSION_EFFECT_DURATION);

	// [확인] 여기서 호출되어 모든 불꽃을 정리합니다.
	ClearAllFireWorks();

	// 01. 용의 콧물을 비활성화.
	mSmoke_and_Fire_RendererPtr->SetEnable(FALSE);

	// 02. 몸체 콜라이더를 비활성화.
	mColliderBody->SetEnable(FALSE);

	// 03. 용의 콧물의 데미지 충돌체를 비활성화.
	mSmokeBody->SetEnable(FALSE);

	// 04. 드래곤 보스 페이지 2를 클리어했다는 플래그 ON
	CCupHeadGameDataBase::DataAcess.bCDragonPhase2Clear = true;

	CCupHeadGameDataBase::DataAcess.bIsKnockOut = true;

	//05. 씬전환을 타이머를 셋팅한다.
	mChageSceneTimer.TimerInit(3.0f);

	// 07. 엔딩씬으로 넘어가기 위한 조건 카운트 1증가
	CCupHeadGameDataBase::DataAcess.AddClearCount(1);

	ASSET_MGR->GetSoundManager()->PlayOneShot("announcer_knockout_0004");
	ASSET_MGR->GetSoundManager()->PlayOneShot("knockout_bell");

}

void CDragonBasePhase2::OnDeath_Update(const FLOAT& DeltaTime)
{
	mBossExplosionTimer.UpdateTime(DeltaTime);
	mChageSceneTimer.UpdateTime(DeltaTime);

	// 만약에 씬전환타이머가 true라면, CSceneChage 시작한다.
	if (mChageSceneTimer.IsReadyTime() == true)
	{
		// 06. 드래곤 보스 페이지를 클리어했다는 플래그 ON
		CCupHeadGameDataBase::DataAcess.bCDragonLevelClear = true;
	}

	if (mBossExplosionTimer.IsReadyTime())
	{
		CDragonBasePhase2::CreateBossExplosion(true);
	}

	
	
}

void CDragonBasePhase2::OnDeath_Exit()
{

}

/// <summary>
/// ////////////////// Smoke(Intro) //////////////////////////////
/// </summary>
void CDragonBasePhase2::OnSmoke_Intro_Enter()
{
	mSmoke_and_Fire_RendererPtr->SetRelativePos({ 135.0f, 265.0f, 0.0f });

	// 처음에 들어올때, "Object_FireSmoke_Intro"으로 전환
	mSmoke_and_Fire_RendererPtr->SetEnable(true);
	mSmoke_and_Fire_Animation->ChangeAnimation("Object_FireSmoke_Intro");

	//ASSET_MGR->GetSoundManager()->PlayOneShot("dragon_left_dragon_smoke_start");
	mAudio->Play("Dragon_Left_Dragon_Smoke_Start");
}

void CDragonBasePhase2::OnSmoke_Intro_Update(const FLOAT& DeltaTime)
{
	if (mSmoke_and_Fire_Animation->IsAnimationJustFinished("Object_FireSmoke_Intro"))
	{
		mStateManager->ChangeState("SmokeLoop");
	}
}

void CDragonBasePhase2::OnSmoke_Intro_Exit()
{

}

/// <summary>
/// ////////////////// Smoke(Loop) //////////////////////////////
/// </summary>
void CDragonBasePhase2::OnSmoke_Loop_Enter()
{
	//mSmokeBody->SetEnable(TRUE);
	mSmoke_and_Fire_Animation->ChangeAnimation("Object_FireSmoke_Loop");
	mSmokeLoopTimer.TimerInit(3.0f);

	//ASSET_MGR->GetSoundManager()->Play("dragon_left_dragon_smoke_loop");
	mAudio->Play("Dragon_Left_Dragon_Smoke_Loop");
}

void CDragonBasePhase2::OnSmoke_Loop_Update(const FLOAT& DeltaTime)
{
	mSmokeLoopTimer.UpdateTime(DeltaTime);

	if (mSmokeLoopTimer.IsReadyTime())
	{
		mStateManager->ChangeState("SmokeOutro");
	}
}

void CDragonBasePhase2::OnSmoke_Loop_Exit()
{
	//ASSET_MGR->GetSoundManager()->Stop("dragon_left_dragon_smoke_loop");
	mAudio->Stop("Dragon_Left_Dragon_Smoke_Loop");
}

/// <summary>
/// ////////////////// Smoke(Outro) //////////////////////////////
/// </summary>
void CDragonBasePhase2::OnSmoke_Outro_Enter()
{
	//mSmokeBody->SetEnable(FALSE);
	mSmoke_and_Fire_Animation->ChangeAnimation("Object_FireSmoke_Outro");

	//ASSET_MGR->GetSoundManager()->PlayOneShot("dragon_left_dragon_smoke_end");
	mAudio->Play("Dragon_Left_Dragon_Smoke_End");
}

void CDragonBasePhase2::OnSmoke_Outro_Update(const FLOAT& DeltaTime)
{
	if (mSmoke_and_Fire_Animation->IsAnimationJustFinished("Object_FireSmoke_Outro"))
	{
		mSmoke_and_Fire_RendererPtr->SetEnable(false);
		mStateManager->ChangeState("Idle");
	}
}

void CDragonBasePhase2::OnSmoke_Outro_Exit()
{

}

void CDragonBasePhase2::OnFire_Intro_Enter()
{
	mSmoke_and_Fire_RendererPtr->SetRelativePos({ 125.0f, 265.0f, 0.0f });

	mSmoke_and_Fire_RendererPtr->SetEnable(true);
	mSmoke_and_Fire_Animation->ChangeAnimation("Object_Fire_Intro");
	//ASSET_MGR->GetSoundManager()->PlayOneShot("dragon_left_dragon_fire_start");

	mAudio->Play("Dragon_Left_Dragon_Fire_Start");
}

void CDragonBasePhase2::OnFire_Intro_Update(const FLOAT& DeltaTime)
{
	if (mSmoke_and_Fire_Animation->IsAnimationJustFinished("Object_Fire_Intro"))
	{
		mStateManager->ChangeState("FireLoop");
	}
}

void CDragonBasePhase2::OnFire_Intro_Exit()
{
	
}

void CDragonBasePhase2::OnFire_Loop_Enter()
{
	mSmokeBody->SetEnable(TRUE);
	mSmoke_and_Fire_Animation->ChangeAnimation("Object_Fire_Loop");
	mFireLoopTimer.TimerInit(3.0f);

	//ASSET_MGR->GetSoundManager()->Play("dragon_left_dragon_fire_loop");
	mAudio->Play("Dragon_Left_Dragon_Fire_Loop");
}

void CDragonBasePhase2::OnFire_Loop_Update(const FLOAT& DeltaTime)
{
	mFireLoopTimer.UpdateTime(DeltaTime);

	if (mFireLoopTimer.IsReadyTime())
	{
		mStateManager->ChangeState("FireOutro");
	}
}

void CDragonBasePhase2::OnFire_Loop_Exit()
{
	//ASSET_MGR->GetSoundManager()->Stop("dragon_left_dragon_fire_loop");
	mAudio->Stop("Dragon_Left_Dragon_Fire_Loop");
}



void CDragonBasePhase2::OnFire_Outro_Enter()
{
	mSmokeBody->SetEnable(FALSE);
	mSmoke_and_Fire_Animation->ChangeAnimation("Object_Fire_Outro");

	//ASSET_MGR->GetSoundManager()->PlayOneShot("dragon_left_dragon_fire_end");
	mAudio->Play("Dragon_Left_Dragon_Fire_End");
}

void CDragonBasePhase2::OnFire_Outro_Update(const FLOAT& DeltaTime)
{
	if (mSmoke_and_Fire_Animation->IsAnimationJustFinished("Object_Fire_Outro"))
	{
		mSmoke_and_Fire_RendererPtr->SetEnable(false);
		mStateManager->ChangeState("Idle");
	}
}

void CDragonBasePhase2::OnFire_Outro_Exit()
{
}

void CDragonBasePhase2::DragonPhase2HP_Binding()
{
	this->mDragonPhase2Hp = mDragonPhase2HpMax;
}

void CDragonBasePhase2::TakeDamage(const int& _Damage)
{
	// 이미 죽었다면 무시
	if (mDragonPhase2Hp <= 0)
	{
		return;
	}

	// 피가 있다면 피를 뺴고,
	this->mDragonPhase2Hp -= _Damage;

	// HP가 0 또는 음수가 되면,
	if (mDragonPhase2Hp <= 0)
	{
		mDragonPhase2Hp = 0;

		if (mStateManager)
		{
			if (mStateManager->GetCurrentStateName() != "Faint")
			{
				mStateManager->ChangeState("Faint");
			}
		}

	}
}

void CDragonBasePhase2::OnDragonPhase2CollisionBegin(const Engine::FVector3D& HitPoint, Engine::CColliderBase* Dest)
{
	if (Dest->GetProfile()->mChannel == ECollisionChannel::PlayerAttack)
	{
		// 데미지를 1씩 준다잉
		CDragonBasePhase2::TakeDamage(CCupHeadGameDataBase::DataAcess.mShareDamageValue);

		// 빨간색
		mBodyRenderPtr->SetTint(1.0f, 0.5f, 0.5f);
		// 투명도 낮춤
		mBodyRenderPtr->SetOpacity(0.7f);
	}

	if (Dest->GetProfile()->mChannel == ECollisionChannel::CPeashooter_EX)
	{
		// 데미지를 1씩 준다잉
		CDragonBasePhase2::TakeDamage(CCupHeadGameDataBase::DataAcess.mPeashooter_EX_DamageValue);

		// 빨간색
		mBodyRenderPtr->SetTint(1.0f, 0.5f, 0.5f);
		// 투명도 낮춤
		mBodyRenderPtr->SetOpacity(0.7f);
	}

	if (Dest->GetProfile()->mChannel == ECollisionChannel::CSpread_EX)
	{
		// 데미지를 1씩 준다잉
		CDragonBasePhase2::TakeDamage(CCupHeadGameDataBase::DataAcess.mSpread_EX_Damage_Value);

		// 빨간색
		mBodyRenderPtr->SetTint(1.0f, 0.5f, 0.5f);
		// 투명도 낮춤
		mBodyRenderPtr->SetOpacity(0.7f);
	}
}

void CDragonBasePhase2::OnDragonPhase2CollisionOverLap(const Engine::FVector3D& HitPoint, Engine::CColliderBase* Dest)
{

}

void CDragonBasePhase2::OnDragonPhase2CollisionEnd(Engine::CColliderBase* Dest)
{

}

void CDragonBasePhase2::CreateBossExplosion(const bool& Active)
{
	if (Active)
	{
		// 먼지 이펙트 생성
		CBossExplosion* pBossExplosion = m_Scene->CreateObj<CBossExplosion>("BossExplosion");
		pBossExplosion->SetZOrder(Engine::Z_Order::Effect);

		// 위치 설정 (플레이어 발밑)
		FVector3D TargetPos = mBodyRenderPtr->GetWorldPosition();

		const float RandomPosX = CGameEngineRandom::MainRandom.RandomFloat(0.0f, 100.f);
		const float RandomPosY = CGameEngineRandom::MainRandom.RandomFloat(0.0f, 200.f);

		TargetPos.x -= RandomPosX; // 발밑으로 위치 조정
		TargetPos.y -= RandomPosY; // 발밑으로 위치 조정
		pBossExplosion->SetWorldPos(TargetPos);
		pBossExplosion->SetWorldScale(680.0f, 780.f);

		ASSET_MGR->GetSoundManager()->PlayOneShot("explosion_boss_death_0001");

		// 300, 500
	}
}

void CDragonBasePhase2::UpdateFireWorks(float DeltaTime)
{
	// 1. 생성 로직
	mFireWorkSpawnTimer.UpdateTime(DeltaTime);

	if (mFireWorkSpawnTimer.IsReadyTime())
	{
		// 생성 위치 (예: 화면 오른쪽)
		
		Engine::FVector3D SpawnPos(0.0f, 0.0f, 0.0f);

		Engine::CSharedPtr<Engine::CSceneObject> pNewFireWork = nullptr;

		if (!mIsLeaderSpawned)
		{
			//// 리더 생성
			pNewFireWork = CContentObjectSpawnPoint::SpawnFireWork(m_Scene, SpawnPos, 0);
			mIsLeaderSpawned = true;
		}
		else
		{
			

			int probs[] = { 20, 40, 40 }; // 각각의 확률
			int values[] = { 1, 2, 3 };

			// 0 ~ 99
			int r = rand() % 100;
			int cumulative = 0;
			int score = 0;

			for (int i = 0; i < 3; i++) 
			{
				cumulative += probs[i];
				if (r < cumulative) 
				{
					score = values[i];

					break;
				}
			}

			int RandomType = score;

			//int RandomType = 1;
			pNewFireWork = CContentObjectSpawnPoint::SpawnFireWork(m_Scene, SpawnPos, RandomType);
		}

		// 벡터에 담아서 관리
		if (pNewFireWork)
		{
			mFireWorkList.push_back(pNewFireWork);
		}
	}

	// 2. 벡터 관리
	// (이미 죽은 객체는 리스트에서 제거)
	auto it = mFireWorkList.begin();
	while (it != mFireWorkList.end())
	{
		if (!(*it)->IsActive())
		{
			it = mFireWorkList.erase(it);
		}
		else
		{
			++it;
		}
	}
}

void CDragonBasePhase2::ClearAllFireWorks()
{
	// 클리어 시 혹은 사망 시 호출하여 모든 불꽃 제거
	for (auto& pObj : mFireWorkList)
	{
		// [수정] !IsActive() 조건 제거 -> 살아있는 객체도 모두 파괴해야 함
		if (pObj)
		{
			pObj->Destroy(); // 씬에서 제거 요청
		}
	}
	mFireWorkList.clear();
}
