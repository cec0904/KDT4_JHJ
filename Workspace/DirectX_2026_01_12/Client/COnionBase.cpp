#include "pch.h"
#include <Engine/CScene.h>

#include "CBossExplosion.h"
#include "CCryLoopEffect.h"

#include "COnionBase.h"

USINGNAMESPACE(Engine)
USINGNAMESPACE(Client)

COnionBase::COnionBase()
	: CSceneObject()
{

}

COnionBase::COnionBase(const COnionBase& Prototype)
	: CSceneObject(Prototype)
{

}

COnionBase::COnionBase(COnionBase&& Prototype) noexcept
	: CSceneObject(Prototype)
{

}

COnionBase::~COnionBase()
{

}

BOOL COnionBase::Init()
{
	CSceneObject::Init();

	//루트
	mRoot = CreateComponent<Engine::CSceneComponent>();
	SetRootComponent(mRoot);

	//그 밑에 본체 스프라이트
	mBaseBossRenderPtr = CreateComponent<Engine::CSpriteComponent>();
	mBaseBossRenderPtr->SetTexture("Tex_BlueBox");
	mBaseBossRenderPtr->SetPivot(0.5f, 0.5f);
	mBaseBossRenderPtr->SetOpacity(mOpcity);
	mBaseBossRenderPtr->SetWorldScale({ 427.f, 500.f });
	mBaseBossRenderPtr->SetRelativePos({ 0.0f, 48.0f });
	mBaseBossRenderPtr->SetZOrder(Engine::FarmZorder::BOSS_GROUND_BASE);

	mRoot->AddChild(mBaseBossRenderPtr);

	//// 충돌체 보스 전체적인
	mColliderBody = CreateComponent<Engine::CColliderOBB2D>();
	mColliderBody->SetBoxSize({ 420.f, 300.f });
	mColliderBody->SetZOrder(Engine::Z_Order::Collider);
	mColliderBody->SetCollisionProfile("OnionBossTakingDamageCollider");

	mColliderBody->SetCollisionBeginFunc(this, &COnionBase::OnTakingDamageBodyCollisionBegin);
	mColliderBody->SetCollisionOverlapFunc(this, &COnionBase::OnTakingDamageBodyCollisionOverlap);
	mColliderBody->SetCollisionEndFunc(this, &COnionBase::OnTakingDamageBodyCollisionEnd);

	mBaseBossRenderPtr->AddChild(mColliderBody);


	// 애니메이션
	mAnimation = mBaseBossRenderPtr->CreateAnimation2D<Engine::CAnimation2D>();
	mAnimation->AddSequence("ONION_INTRO", 1.5f, 1.0f, false, false);
	mAnimation->AddSequence("ONION_IDLE", 1.0f, 1.0f, true, false);
	mAnimation->AddSequence("ONION_IDLE_REVERSE", 1.0f, 1.0f, true, true);
	mAnimation->AddSequence("ONION_CRY_INTRO", 1.0f, 1.0f, true, false);
	mAnimation->AddSequence("ONION_CRY_START", 0.5f, 1.0f, true, false);
	mAnimation->AddSequence("ONION_CRY_LOOP", 0.5f, 1.0f, true, false);
	mAnimation->AddSequence("ONION_CRY_WAIT", 0.5f, 1.0f, true, false);
	mAnimation->AddSequence("ONION_PAINT", 0.5f, 1.0f, true, false);

	mAnimation->SetEndFunction("ONION_INTRO", this, &COnionBase::Boss_Intro_Animation_End);
	mAnimation->AddNotify("ONION_INTRO", 1, this, &COnionBase::Boss_Intro_Animation_Notify);


	// 앞쪽 구덩이
	mFrontPitRenderPtr = CreateComponent<Engine::CSpriteComponent>();
	mFrontPitRenderPtr->SetTexture("Tex_GreenBox", TEXT("Texture\\DebugImage\\GreenBox.png"));
	mFrontPitRenderPtr->SetPivot({ 0.5f, 0.5f });
	mFrontPitRenderPtr->SetOpacity(mOpcity);


	mFrontPitRenderPtr->SetWorldScale({ 852.12f, 504.0f });
	mFrontPitRenderPtr->SetRelativePos(0.0f, -20.0f);
	mFrontPitRenderPtr->SetZOrder(Engine::FarmZorder::BOSS_GROUND_FRONT);

	mRoot->AddChild(mFrontPitRenderPtr);

	mFrontPitAnimation = mFrontPitRenderPtr->CreateAnimation2D<Engine::CAnimation2D>();
	mFrontPitAnimation->AddSequence("GROUND_FRONT_INTRO", 1.0f, 1.0f, false, false);
	mFrontPitAnimation->SetEndFunction("GROUND_FRONT_INTRO", this, &COnionBase::Boss_Front_Pit_End);
	mFrontPitAnimation->AddNotify("GROUND_FRONT_INTRO", 7, this, &COnionBase::Boss_Front_Pit_Notify);
	mFrontPitAnimation->AddNotify("GROUND_FRONT_INTRO", 1, this, &COnionBase::Boss_Front_Pit_Start_Notify);

	// 뒤쪽 구덩이
	mFrontPitDirtRenderPtr = CreateComponent<Engine::CSpriteComponent>();
	mFrontPitDirtRenderPtr->SetTexture("Tex_Ground_Back_Idle", TEXT("Texture\\Level\\BossFarmLevel\\ground_back_idle.png"));
	mFrontPitDirtRenderPtr->SetPivot({ 0.5f, 0.5f });

	mFrontPitDirtRenderPtr->SetWorldScale({ 421.6f, 168.0f });
	mFrontPitDirtRenderPtr->SetRelativePos(0.0f, -130.0f);
	mFrontPitDirtRenderPtr->SetZOrder(Engine::FarmZorder::BOSS_GROUND_BACK);
	mFrontPitDirtRenderPtr->SetOpacity(1.0f);
	mFrontPitDirtRenderPtr->SetEnable(false);

	mRoot->AddChild(mFrontPitDirtRenderPtr);


	// 앞쪽 흙더미
	mFrontDirt_Idle_RenderPtr = CreateComponent<Engine::CSpriteComponent>();
	mFrontDirt_Idle_RenderPtr->SetTexture("Tex_Ground_Front_Idle", TEXT("Texture\\Level\\BossFarmLevel\\ground_front_idle.png"));
	mFrontDirt_Idle_RenderPtr->SetPivot({ 0.5f, 0.3f });

	// WorldScale
	//mFrontDirt_Idle_RenderPtr->SetWorldScale({ 548.08f, 163.80f });
	mFrontDirt_Idle_RenderPtr->SetWorldScale({ 548.08f, 183.80f });
	mFrontDirt_Idle_RenderPtr->SetRelativePos(0.0f, -210.0f);
	mFrontDirt_Idle_RenderPtr->SetZOrder(Engine::FarmZorder::BOSS_GROUND_FRONT);
	mFrontDirt_Idle_RenderPtr->SetOpacity(1.0f);
	mFrontDirt_Idle_RenderPtr->SetEnable(false);

	mRoot->AddChild(mFrontDirt_Idle_RenderPtr);


	mBaseBossRenderPtr->SetEnable(false);

	{
		mAudio = CreateComponent<Engine::CAudioComponent>();

		// 반복 X
		mAudio->AddSound("Onion_Rise", "onion_rise", false);      

		// 반복 O 
		mAudio->AddSound("Onion_Crying", "onion_crying", true);   
	}

	// 패턴 집어넣기
	{
		mVecState.push_back(EOnionBossState::CryIntro);
		
		mVecState.push_back(EOnionBossState::Cry_start);

	
		
		mVecState.push_back(EOnionBossState::CryLoopAttack);
		mVecState.push_back(EOnionBossState::CryLoopAttack);
		mVecState.push_back(EOnionBossState::CryLoopAttack);
		mVecState.push_back(EOnionBossState::CryLoopAttack);
		mVecState.push_back(EOnionBossState::CryLoopAttack);
		mVecState.push_back(EOnionBossState::CryLoopAttack);
		mVecState.push_back(EOnionBossState::CryLoopAttack);
		mVecState.push_back(EOnionBossState::CryLoopAttack);
		mVecState.push_back(EOnionBossState::CryLoopAttack);
		mVecState.push_back(EOnionBossState::CryLoopAttack);
		mVecState.push_back(EOnionBossState::CryLoopAttack);
		mVecState.push_back(EOnionBossState::CryLoopAttack);
		mVecState.push_back(EOnionBossState::CryLoopAttack);
		mVecState.push_back(EOnionBossState::CryLoopAttack);
		mVecState.push_back(EOnionBossState::CryLoopAttack);

		mVecState.push_back(EOnionBossState::CryWait);
		mVecState.push_back(EOnionBossState::CryWait);
		mVecState.push_back(EOnionBossState::CryWait);

		mVecState.push_back(EOnionBossState::Cry_start);

		mVecState.push_back(EOnionBossState::CryLoopAttack);
		mVecState.push_back(EOnionBossState::CryLoopAttack);
		mVecState.push_back(EOnionBossState::CryLoopAttack);
		mVecState.push_back(EOnionBossState::CryLoopAttack);
		mVecState.push_back(EOnionBossState::CryLoopAttack);
		mVecState.push_back(EOnionBossState::CryLoopAttack);
		mVecState.push_back(EOnionBossState::CryLoopAttack);
		mVecState.push_back(EOnionBossState::CryLoopAttack);
		mVecState.push_back(EOnionBossState::CryLoopAttack);
		mVecState.push_back(EOnionBossState::CryLoopAttack);
		mVecState.push_back(EOnionBossState::CryLoopAttack);
		mVecState.push_back(EOnionBossState::CryLoopAttack);
		mVecState.push_back(EOnionBossState::CryLoopAttack);
		mVecState.push_back(EOnionBossState::CryLoopAttack);
		mVecState.push_back(EOnionBossState::CryLoopAttack);

	}

	{
		COnionBase::OnionBossHP_Binding();
	}

	{
		mDamageEffectTimer.TimerInit(CCupHeadGameDataBase::DataAcess.DAMAGE_EFFECT_DURATION);
		mBossExplosionTimer.TimerInit(CCupHeadGameDataBase::DataAcess.BOSS_EXPLOSION_EFFECT_DURATION);
	}

	return TRUE;
}

BOOL COnionBase::Init(const char* FileName)
{
	CSceneObject::Init(FileName);

	return TRUE;
}

HRESULT COnionBase::PreUpdate(FLOAT DeltaTime)
{
	CSceneObject::PreUpdate(DeltaTime);

	// 구덩이 튀어 나오는 애니메이션이 끝났다면,
	if (mbIsFrontFitAnimationEnd == true)
	{
		// 보스몬스터를 보이도록 해라!
		mBaseBossRenderPtr->SetEnable(true);
	}

	mBaseBossRenderPtr->SetOpacity(mOpcity);
	mFrontPitRenderPtr->SetOpacity(mOpcity);

	// CoolDownTimer 돌려주고,
	mDamageEffectTimer.UpdateTime(DeltaTime);

	mBossExplosionTimer.UpdateTime(DeltaTime);

	if (mDamageEffectTimer.IsReadyTime())
	{
		mBaseBossRenderPtr->SetTint(1.0f, 1.0f, 1.0f);  // 기본 색상
		mBaseBossRenderPtr->SetOpacity(1.0f);            // 완전 불투명
	}

	COnionBase::ProcessBossLogic();

	return S_OK;
}

HRESULT COnionBase::Update(FLOAT DeltaTime)
{
	CSceneObject::Update(DeltaTime);

	// Idle 상태가 끝났고, 보스 인트로 애니메이션도 끝났다면,
	if (GetStateIdle() && mbIsOnionBoss_Intro_AnimationEnd)
	{
		const EOnionBossState::Type nextState = ComputeState();
		ApplyState(nextState);
	}

	if (m_State == EOnionBossState::Faint)
	{
		COnionBase::OnionTearsProjectilesClear(true);

		if (mBossExplosionTimer.IsReadyTime())
		{
			COnionBase::CreateBossExplosion(true);
		}

		// 1. 타이머 감소
		mShrinkTimer -= DeltaTime;

		if (mShrinkTimer < 0.0f)
		{
			if (mBossExplosionTimer.IsReadyTime())
			{
				//COnionBase::CreateBossExplosion(true);
			}

			mCropTimer -= DeltaTime;
			// 3초 동안 1.0 -> 0.0 으로 줄어들게 계산
			mBaseBossRenderPtr->SinkWithCrop(DeltaTime, 100.0f, mAccumulatedSinkDist, 610.f);
		}

		// 이미지 삭제
		if (mCropTimer <= 0.0f)
		{
			// 뒷 구덩이 이미지
			mFrontPitRenderPtr->SetEnable(false);
			// 앞 인트로 구덩이 이미지(애니메이션)
			mFrontPitDirtRenderPtr->SetEnable(false);
			// 앞 구덩이 이미지
			mFrontDirt_Idle_RenderPtr->SetEnable(false);

			// 양파 보스 클리어 확인
			CCupHeadGameDataBase::DataAcess.bIsOnionClear = true;

			//COnionBase::CreateBossExplosion(false);
			
			// 보스 삭제
			COnionBase::BossDestroy(true);

		}
	}

	return S_OK;
}

HRESULT COnionBase::PostUpdate(FLOAT DeltaTime)
{
	CSceneObject::PostUpdate(DeltaTime);

	return S_OK;
}

HRESULT COnionBase::Collision(FLOAT DeltaTime)
{
	CSceneObject::Collision(DeltaTime);

	return S_OK;
}

HRESULT COnionBase::PreRender(FLOAT DeltaTime)
{
	CSceneObject::PreRender(DeltaTime);

	return S_OK;
}

HRESULT COnionBase::Render(FLOAT DeltaTime)
{
	CSceneObject::Render(DeltaTime);

	return S_OK;
}

HRESULT COnionBase::PostRender(FLOAT DeltaTime)
{
	CSceneObject::PostRender(DeltaTime);

	return S_OK;
}

COnionBase* COnionBase::Clone()
{
	return new COnionBase(*this);
}

HRESULT COnionBase::SceneDebugRender(FLOAT DeltaTime)
{
	CSceneObject::SceneDebugRender(DeltaTime);

#ifdef _DEBUG
	ImGui::Begin("OnionBoss");
	ImGui::SliderFloat("Opacity", &mOpcity, 0.0f, 1.0f);
	ImGui::Text("OnionBoss HPMax :  %d", mOnionHpMax);
	ImGui::Text("OnionBoss HP :  %d", mOnionHp);
	ImGui::End();
#endif // _DEBUG

	return S_OK;
}

EOnionBossState::Type COnionBase::ComputeState()
{
	if (mVecState.empty())
	{
		return EOnionBossState::Type::CryIntro;
	}

	size_t vecSize = mVecState.size();

	// 0번을 고르고,
	const EOnionBossState::Type nextState = mVecState[SelectBossStateIndex];

	// 0 + 1, 1 + 1.. 벡터에 들어간 난수 차례대로 배출함.
	SelectBossStateIndex = (SelectBossStateIndex + 1) % vecSize;

	return nextState;
}

void COnionBase::ApplyState(EOnionBossState::Type state)
{
	SetStateIdle(false);
	mbIsOnionBoss_Attack_AnimationEnd = false;

	mbIsOnionBoss_Cry_AnimationEnd = false;

	mbIsOnionBoss_Cry_Start_AnimationEnd = false;

	mbIsOnionBoss_Cry_Loop_AnimationEnd = false;

	mbIsOnionBoss_Cry_Wait_AnimationEnd = false;

	// 죽음 상태로 전환 시 기존 상태 리셋 무시
	if (state == EOnionBossState::Type::Faint)
	{
		m_PrevState = m_State;
		m_State = state;

		mShrinkTimer = CCupHeadGameDataBase::DataAcess.SHRINK_TIMER;
		mCropTimer = CCupHeadGameDataBase::DataAcess.ONION_CROP_TIMER;
		mAccumulatedSinkDist = 0.0f; // 리셋

		// 이제 보스 본체 스케일만 해도 영향 받지 않는다. 후,, 더미 이용 잘 해야겠네..
		mBaseBossRenderPtr->SetRelativePos({ 0.0f, 100.f });
		mBaseBossRenderPtr->SetWorldScale({ 400.f, 610.f });
		mAnimation->ChangeAnimation("ONION_PAINT");
		// 죽었을 때..
		mColliderBody->SetEnable(false);

		StopCryLoopEffects(); // 울음 이펙트 정리

		if (mAudio)
		{
			mAudio->Stop("Onion_Crying"); // 사운드 정지
		}

		return;
	}


	if (m_State == state)
	{
		
		if (state == EOnionBossState::CryIntro)
		{
			mAnimation->ResetFrame();
		}
		else if (state == EOnionBossState::Cry_start)
		{
			mAnimation->ResetFrame();
			CreateCryLoopEffects(); // 이펙트 생성

		}
		else if (state == EOnionBossState::CryLoopAttack)
		{
			mAnimation->ResetFrame();
			
			COnionBase::CreateOnionTearsProjectile();
		}
		else if (state == EOnionBossState::CryWait)
		{
			mAnimation->ResetFrame();
		}
	}

	m_PrevState = m_State;
	m_State = state;

	switch (state)
	{
	case EOnionBossState::CryIntro:
	{
		StopCryLoopEffects();

		if (mAudio)
		{
			mAudio->Stop("Onion_Crying"); // 혹시 모르니 정지
		}

		mAnimation->ChangeAnimation("ONION_CRY_INTRO");
		mAnimation->SetEndFunction("ONION_CRY_INTRO", this, &COnionBase::Boss_CryIntro_AnimationEnd);
		mBaseBossRenderPtr->SetWorldScale({ 400.f, 450.f });
		mBaseBossRenderPtr->SetRelativePos({ 0.0f, 20.0f });
		mFrontPitDirtRenderPtr->SetRelativePos(0.0f, -70.0f);
		mFrontDirt_Idle_RenderPtr->SetRelativePos(0.0f, -220.0f);

		break;
	}
	case EOnionBossState::Cry_start:
	{

		mAnimation->ChangeAnimation("ONION_CRY_START");
		mAnimation->SetEndFunction("ONION_CRY_START", this, &COnionBase::Boss_CryStart_AnimationEnd);
		mBaseBossRenderPtr->SetWorldScale({ 427.f, 450.f });
		mBaseBossRenderPtr->SetRelativePos({ 0.0f, 30.0f });
		mFrontPitDirtRenderPtr->SetRelativePos(0.0f, -100.0f);
		mFrontDirt_Idle_RenderPtr->SetRelativePos(0.0f, -220.0f);

		CreateCryLoopEffects();

		// 울기 시작할 때 사운드 재생
		if (mAudio)
		{
			mAudio->Play("Onion_Crying");
		}

		break;
	}
	case EOnionBossState::CryLoopAttack:
	{
		mAnimation->ChangeAnimation("ONION_CRY_LOOP");
		mAnimation->SetEndFunction("ONION_CRY_LOOP", this, &COnionBase::Boss_CryLoop_AnimationEnd);
		mBaseBossRenderPtr->SetWorldScale({ 400.f, 410.f });
		mBaseBossRenderPtr->SetRelativePos({ 0.0f, 10.0f });
		mFrontPitDirtRenderPtr->SetRelativePos(0.0f, -110.0f);
		mFrontDirt_Idle_RenderPtr->SetRelativePos(0.0f, -220.0f);

		COnionBase::CreateOnionTearsProjectile();

		break;
	}
	case EOnionBossState::CryWait:
	{
		// CryWait
		StopCryLoopEffects();

		// 울음 멈추고 대기할 때 사운드 정지
		if (mAudio)
		{
			mAudio->Stop("Onion_Crying");
		}

		mAnimation->ChangeAnimation("ONION_CRY_WAIT");
		mAnimation->SetEndFunction("ONION_CRY_WAIT", this, &COnionBase::Boss_CryWait_AnimationEnd);
		mBaseBossRenderPtr->SetWorldScale({ 400.f, 410.f });
		mBaseBossRenderPtr->SetRelativePos({ 0.0f, 30.0f });
		mFrontPitDirtRenderPtr->SetRelativePos(0.0f, -110.0f);
		mFrontDirt_Idle_RenderPtr->SetRelativePos(0.0f, -220.0f);

		break;
	}
	default:
		break;
	}
}

void COnionBase::Boss_Intro_Animation_End()
{
	mbIsOnionBoss_Intro_AnimationEnd = true;
	SetStateIdle(true);
}

void COnionBase::Boss_Intro_Animation_Notify()
{

}

void COnionBase::Boss_Front_Pit_End()
{
	// 끝났으면 Render를 안하고,
	mFrontPitRenderPtr->SetEnable(false);
	mFrontDirt_Idle_RenderPtr->SetEnable(true);
	mFrontPitDirtRenderPtr->SetEnable(true);
}

void COnionBase::Boss_Front_Pit_Notify()
{
	// 구덩이 애니메이션이 끝났다는 것을 알려주고,
	mbIsFrontFitAnimationEnd = true;
	mAnimation->ResetFrame();
}


void COnionBase::Boss_Front_Pit_Start_Notify()
{
	if (mAudio)
	{
		mAudio->Play("Onion_Rise");
	}
}


void COnionBase::Boss_CryIntro_AnimationEnd()
{
	mbIsOnionBoss_Cry_AnimationEnd = true;
	SetStateIdle(true);
}

void COnionBase::Boss_CryIntro_Animation_Notify()
{

}

void COnionBase::Boss_CryStart_AnimationEnd()
{
	mbIsOnionBoss_Cry_Start_AnimationEnd = true;
	SetStateIdle(true);
}

void COnionBase::Boss_CryStart_Animation_Notify()
{
}

void COnionBase::Boss_CryLoop_AnimationEnd()
{
	mbIsOnionBoss_Cry_Loop_AnimationEnd = true;
	SetStateIdle(true);
}

void COnionBase::Boss_CryLoop_Animation_Notify()
{

}

void COnionBase::Boss_CryWait_AnimationEnd()
{
	mbIsOnionBoss_Cry_Wait_AnimationEnd = true;
	SetStateIdle(true);
}

void COnionBase::Boss_CryWait_Animation_Notify()
{

}

void COnionBase::CreateCryLoopRightEffect()
{
	// 먼지 이펙트 생성
	CCryLoopEffect* CryLoopEffect = m_Scene->CreateObj<CCryLoopEffect>("CCryLoopEffect");
	CryLoopEffect->SetZOrder(Engine::FarmZorder::BOSS_CRY_EFFECT);

	// 위치 설정 (플레이어 발밑)
	FVector3D CryPos = mRoot->GetWorldPosition();
	CryPos.x = 630.0f;
	CryPos.y = 400.0f;
	CryLoopEffect->SetStartPostion(CryPos);
	CryLoopEffect->SetWorldScale(1259.7f, 779.0f);

	// 방향 설정
	CryLoopEffect->SetFlip(false);
}

void COnionBase::CreateCryLoopLeftEffect()
{
	// 먼지 이펙트 생성
	CCryLoopEffect* CryLoopEffect = m_Scene->CreateObj<CCryLoopEffect>("CCryLoopEffect");
	CryLoopEffect->SetZOrder(Engine::FarmZorder::BOSS_CRY_EFFECT);

	// 위치 설정 (플레이어 발밑)
	FVector3D CryPos = mRoot->GetWorldPosition();
	CryPos.x = -630.0f;
	CryPos.y = 400.0f;
	CryLoopEffect->SetStartPostion(CryPos);
	CryLoopEffect->SetWorldScale(1259.7f, 779.0f);

	// 방향 설정
	CryLoopEffect->SetFlip(true);
}

void COnionBase::CreateOnionTearsProjectile()
{
	// 인자 없이 씬 포인터만 넘기면 끝!
	auto projectile = CContentObjectSpawnPoint::SpawnOnionTears(m_Scene);

	if (projectile)
	{
		mOnionTearsProjectile.push_back(projectile);
	}
}

void COnionBase::OnionTearsProjectilesClear(bool active)
{
	if (active)
	{
		// 모든 유도탄 비활성화 또는 삭제
		for (auto& proj : mOnionTearsProjectile)
		{
			if (proj)
			{
				//proj->SetEnable(false); // 또는 proj->Destroy();
				proj->Destroy(); // 또는 proj->Destroy();
			}
		}
		mOnionTearsProjectile.clear();

		//// 보스 자신 삭제
		//this->Destroy();
	}
}

void COnionBase::OnionBossHP_Binding()
{
	mOnionHp = mOnionHpMax;
}

void COnionBase::ProcessBossLogic()
{
	if (mOnionHp <= 0 && m_State != EOnionBossState::Type::Faint)
	{
		ApplyState(EOnionBossState::Type::Faint);
	}
}

void COnionBase::OnTakingDamageBodyCollisionBegin(const Engine::FVector3D& HitPoint, Engine::CColliderBase* Dest)
{
	if (Dest->GetProfile()->mChannel == ECollisionChannel::PlayerAttack)
	{
		// 데미지를 1씩 준다잉
		COnionBase::TakeDamage(CCupHeadGameDataBase::DataAcess.mShareDamageValue);

		// 빨간색
		mBaseBossRenderPtr->SetTint(1.0f, 0.5f, 0.5f);
		// 투명도 낮춤
		mBaseBossRenderPtr->SetOpacity(0.7f);
	}

	if (Dest->GetProfile()->mChannel == ECollisionChannel::CPeashooter_EX)
	{
		// 데미지를 1씩 준다잉
		COnionBase::TakeDamage(CCupHeadGameDataBase::DataAcess.mPeashooter_EX_DamageValue);

		// 빨간색
		mBaseBossRenderPtr->SetTint(1.0f, 0.5f, 0.5f);
		// 투명도 낮춤
		mBaseBossRenderPtr->SetOpacity(0.7f);
	}

	
	if (Dest->GetProfile()->mChannel == ECollisionChannel::CSpread_EX)
	{
		// 데미지를 1씩 준다잉
		COnionBase::TakeDamage(CCupHeadGameDataBase::DataAcess.mSpread_EX_Damage_Value);

		// 빨간색
		mBaseBossRenderPtr->SetTint(1.0f, 0.5f, 0.5f);
		// 투명도 낮춤
		mBaseBossRenderPtr->SetOpacity(0.7f);
	}
}

void COnionBase::OnTakingDamageBodyCollisionOverlap(const Engine::FVector3D& HitPoint, Engine::CColliderBase* Dest)
{

}

void COnionBase::OnTakingDamageBodyCollisionEnd(Engine::CColliderBase* Dest)
{

}

void COnionBase::TakeDamage(const int& _Damage)
{
	this->mOnionHp-= _Damage;

	// HP가 0 또는 음수가 되면,
	if (mOnionHp <= 0)
	{
		mOnionHp = 0;
	}
}

void COnionBase::BossDestroy(const bool& _Active)
{
	if (_Active)
	{
		// 보스 삭제
		this->Destroy();
	}
}

void COnionBase::CreateBossExplosion(const bool& Active)
{
	if (Active)
	{
		// 먼지 이펙트 생성
		CBossExplosion* pBossExplosion = m_Scene->CreateObj<CBossExplosion>("BossExplosion");
		pBossExplosion->SetZOrder(Engine::Z_Order::Effect);

		// 위치 설정 (플레이어 발밑)
		FVector3D TargetPos = mBaseBossRenderPtr->GetWorldPosition();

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

// 이펙트 생성 (중복 방지)
void COnionBase::CreateCryLoopEffects()
{
	// 이미 있다면 중복 생성 방지
	if (mLeftCryEffect || mRightCryEffect)
		return;

	// 오른쪽 이펙트
	mRightCryEffect = m_Scene->CreateObj<CCryLoopEffect>("RightCryEffect");

	FVector3D CryPos = mRoot->GetWorldPosition();
	CryPos.x = 630.0f;
	CryPos.y = 400.0f;
	mRightCryEffect->SetStartPostion(CryPos);
	mRightCryEffect->SetFlip(false);

	// 왼쪽 이펙트
	mLeftCryEffect = m_Scene->CreateObj<CCryLoopEffect>("LeftCryEffect");

	CryPos.x = -630.0f;
	CryPos.y = 400.0f;
	mLeftCryEffect->SetStartPostion(CryPos);
	mLeftCryEffect->SetFlip(true);
}

// 이펙트 종료
void COnionBase::StopCryLoopEffects()
{
	if (mLeftCryEffect)
	{
		mLeftCryEffect->StopLoopEffect(); // End 애니메이션 재생 후 Destroy
		mLeftCryEffect = nullptr;
	}

	if (mRightCryEffect)
	{
		mRightCryEffect->StopLoopEffect();
		mRightCryEffect = nullptr;
	}
}

