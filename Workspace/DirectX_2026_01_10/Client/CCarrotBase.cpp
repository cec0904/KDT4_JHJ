#include "pch.h"
#include <Engine/CScene.h>

#include "CBossExplosion.h"
#include "CCarrotilleryProjectile.h"
#include "CCarrotBeamProjectile.h"

#include "CCarrotBase.h"

#include "CSceneManager.h"

USINGNAMESPACE(Engine)
USINGNAMESPACE(Client)

CCarrotBase::CCarrotBase()
	:CSceneObject()
{
}

CCarrotBase::CCarrotBase(const CCarrotBase& Prototype)
	:CSceneObject(Prototype)
{
}

CCarrotBase::CCarrotBase(CCarrotBase&& Prototype) noexcept
	:CSceneObject(Prototype)
{
}

CCarrotBase::~CCarrotBase()
{
}

BOOL CCarrotBase::Init()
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
	mBaseBossRenderPtr->SetWorldScale({ 527.f, 600.f });
	mBaseBossRenderPtr->SetRelativePos({ 0.0f, 48.0f });
	mBaseBossRenderPtr->SetZOrder(Engine::FarmZorder::CARROT_BOSS);

	mRoot->AddChild(mBaseBossRenderPtr);

	//// 충돌체 보스 전체적인
	mColliderBody = CreateComponent<Engine::CColliderOBB2D>();
	mColliderBody->SetBoxSize({ 150.f, 150.f });
	mColliderBody->SetRelativePos(0.0f, 50.0f);
	mColliderBody->SetZOrder(Engine::Z_Order::Collider);
	mColliderBody->SetCollisionProfile("CarrotBossTakingDamageCollider");

	mColliderBody->SetCollisionBeginFunc(this, &CCarrotBase::OnTakingDamageBodyCollisionBegin);
	mColliderBody->SetCollisionOverlapFunc(this, &CCarrotBase::OnTakingDamageBodyCollisionOverlap);
	mColliderBody->SetCollisionEndFunc(this, &CCarrotBase::OnTakingDamageBodyCollisionEnd);

	mBaseBossRenderPtr->AddChild(mColliderBody);


	// 애니메이션
	mAnimation = mBaseBossRenderPtr->CreateAnimation2D<Engine::CAnimation2D>();
	mAnimation->AddSequence("CARROT_INTRO", 1.5f, 1.0f, false, false);
	mAnimation->AddSequence("CARROT_IDLE", 1.0f, 1.0f, true, false);
	mAnimation->AddSequence("CARROT_BEAM_IDLE", 1.0f, 1.0f, true, false);
	mAnimation->AddSequence("CARROT_BEAM", 1.0f, 1.0f, true, false);
	mAnimation->AddSequence("CARROT_FAINT", 1.0f, 1.0f, true, false);
	// mAnimation->AddSequence("ONION_CRY_START", 0.5f, 1.0f, true, false);
	// mAnimation->AddSequence("ONION_CRY_LOOP", 0.5f, 1.0f, true, false);
	// mAnimation->AddSequence("ONION_CRY_WAIT", 0.5f, 1.0f, true, false);
	// mAnimation->AddSequence("ONION_PAINT", 0.5f, 1.0f, true, false);

	mAnimation->SetEndFunction("CARROT_INTRO", this, &CCarrotBase::Boss_Intro_Animation_End);
	mAnimation->AddNotify("CARROT_INTRO", 1, this, &CCarrotBase::Boss_Intro_Animation_Notify);

	mAnimation->SetEndFunction("CARROT_IDLE", this, &CCarrotBase::Boss_Idle_Animation_End);
	mAnimation->AddNotify("CARROT_IDLE", 1, this, &CCarrotBase::Boss_Idle_Animation_Notify); // 1번 프레임에서 호출

	// 앞쪽 구덩이
	mFrontPitRenderPtr = CreateComponent<Engine::CSpriteComponent>();
	mFrontPitRenderPtr->SetTexture("Tex_GreenBox", TEXT("Texture\\DebugImage\\GreenBox.png"));
	mFrontPitRenderPtr->SetPivot({ 0.5f, 0.5f });
	mFrontPitRenderPtr->SetOpacity(mOpcity);


	mFrontPitRenderPtr->SetWorldScale({ 822.12f, 504.0f });
	mFrontPitRenderPtr->SetRelativePos(0.0f, -20.0f);
	mFrontPitRenderPtr->SetZOrder(Engine::FarmZorder::CARROT_BOSS_FRONT_DIRT);

	mRoot->AddChild(mFrontPitRenderPtr);

	mFrontPitAnimation = mFrontPitRenderPtr->CreateAnimation2D<Engine::CAnimation2D>();
	mFrontPitAnimation->AddSequence("GROUND_FRONT_INTRO", 1.0f, 1.0f, false, false);
	mFrontPitAnimation->SetEndFunction("GROUND_FRONT_INTRO", this, &CCarrotBase::Boss_Front_Pit_End);
	mFrontPitAnimation->AddNotify("GROUND_FRONT_INTRO", 7, this, &CCarrotBase::Boss_Front_Pit_Notify);
	mFrontPitAnimation->AddNotify("GROUND_FRONT_INTRO", 1, this, &CCarrotBase::Boss_Front_Pit_Start_Notify);

	// 뒤쪽 구덩이
	mFrontPitDirtRenderPtr = CreateComponent<Engine::CSpriteComponent>();
	mFrontPitDirtRenderPtr->SetTexture("Tex_Ground_Back_Idle", TEXT("Texture\\Level\\BossFarmLevel\\ground_back_idle.png"));
	mFrontPitDirtRenderPtr->SetPivot({ 0.5f, 0.5f });

	mFrontPitDirtRenderPtr->SetWorldScale({ 421.6f, 100.0f });
	mFrontPitDirtRenderPtr->SetRelativePos(0.0f, -130.0f);
	mFrontPitDirtRenderPtr->SetZOrder(Engine::FarmZorder::CARROT_BOSS_NEAR_FRONT);
	mFrontPitDirtRenderPtr->SetOpacity(1.0f);
	mFrontPitDirtRenderPtr->SetEnable(false);

	mRoot->AddChild(mFrontPitDirtRenderPtr);


	// 앞쪽 흙더미
	mFrontDirt_Idle_RenderPtr = CreateComponent<Engine::CSpriteComponent>();
	mFrontDirt_Idle_RenderPtr->SetTexture("Tex_Ground_Front_Idle", TEXT("Texture\\Level\\BossFarmLevel\\ground_front_idle.png"));
	mFrontDirt_Idle_RenderPtr->SetPivot({ 0.5f, 0.3f });

	// WorldScale
	mFrontDirt_Idle_RenderPtr->SetWorldScale({ 548.08f, 163.80f });
	mFrontDirt_Idle_RenderPtr->SetRelativePos(0.0f, -210.0f);
	mFrontDirt_Idle_RenderPtr->SetZOrder(Engine::FarmZorder::CARROT_BOSS_FRONT_DIRT);
	mFrontDirt_Idle_RenderPtr->SetOpacity(1.0f);
	mFrontDirt_Idle_RenderPtr->SetEnable(false);

	mRoot->AddChild(mFrontDirt_Idle_RenderPtr);

	mFrontBeam_Eye_RenderPtr = CreateComponent<Engine::CSpriteComponent>();
	mFrontBeam_Eye_RenderPtr->SetTexture("Tex_Carrot_Front_Eye", TEXT("Texture\\Level\\BossFarmLevel\\carrot_beam_eye.png"));
	mFrontBeam_Eye_RenderPtr->SetPivot({ 0.5f, 0.5f });

	// WorldScale
	mFrontBeam_Eye_RenderPtr->SetWorldScale({ 111.f, 100.f });
	mFrontBeam_Eye_RenderPtr->SetRelativePos(-2.0f, 100.0f);
	mFrontBeam_Eye_RenderPtr->SetZOrder(Engine::FarmZorder::CARROT_BOSS_FRONT_DIRT);
	mFrontBeam_Eye_RenderPtr->SetOpacity(1.0f);
	mFrontBeam_Eye_RenderPtr->SetEnable(false);

	mFrontBeamEyeAnimation = mFrontBeam_Eye_RenderPtr->CreateAnimation2D<Engine::CAnimation2D>();
	mFrontBeamEyeAnimation->AddSequence("CARROT_BEAM_EYE", 0.5f, 1.0f, true, false);

	mAnimation->SetEndFunction("CARROT_BEAM", this, &CCarrotBase::Boss_Beam_Animation_End);
	mAnimation->AddNotify("CARROT_BEAM", 1, this, &CCarrotBase::Boss_Beam_Animation_Notify);

	mRoot->AddChild(mFrontBeam_Eye_RenderPtr);

	mBaseBossRenderPtr->SetEnable(false);

	mFrontBeam_Eye_RenderPtr->SetEnable(false);

	{
		mAudio = CreateComponent<Engine::CAudioComponent>();
		mAudio->AddSound("Carrot_Rise", "carrot_rise", false);

		mAudio->AddSound("Carrot_Attack_Start", "carrot_attack_start", false);
		mAudio->AddSound("Carrot_Attack_Loop", "carrot_attack_loop", false);
		mAudio->AddSound("Carrot_Beam", "carrot_beam", false);
	}

	// 패턴 집어넣기
	{
		mVecState.push_back(ECarrotBossState::Idle);
		mVecState.push_back(ECarrotBossState::Idle);
		mVecState.push_back(ECarrotBossState::Idle);
		mVecState.push_back(ECarrotBossState::Idle);
		mVecState.push_back(ECarrotBossState::Idle);
		mVecState.push_back(ECarrotBossState::Idle_Beam);
		mVecState.push_back(ECarrotBossState::Beam);
	}

	{
		CCarrotBase::CarrotBossHP_Binding();
	}

	{
		mDamageEffectTimer.TimerInit(CCupHeadGameDataBase::DataAcess.DAMAGE_EFFECT_DURATION);
		mBossExplosionTimer.TimerInit(CCupHeadGameDataBase::DataAcess.BOSS_EXPLOSION_EFFECT_DURATION);
		mmBeamTimer.TimerInit(0.2f);
	}

	return TRUE;
}

BOOL CCarrotBase::Init(const char* FileName)
{
	CSceneObject::Init(FileName);

	return TRUE;
}

HRESULT CCarrotBase::PreUpdate(FLOAT DeltaTime)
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

	if (m_PrevState == Client::ECarrotBossState::Beam)
	{
		mBeamCount = 0;
	}

	// CoolDownTimer 돌려주고,
	mmBeamTimer.UpdateTime(DeltaTime);

	// CoolDownTimer 돌려주고,
	mDamageEffectTimer.UpdateTime(DeltaTime);

	mBossExplosionTimer.UpdateTime(DeltaTime);

	if (mDamageEffectTimer.IsReadyTime())
	{
		mBaseBossRenderPtr->SetTint(1.0f, 1.0f, 1.0f);  // 기본 색상
		mBaseBossRenderPtr->SetOpacity(1.0f);            // 완전 불투명
	}

	if (mBeamCount < 5)
	{
		if (mmBeamTimer.IsReadyTime())
		{
			if (m_State == Client::ECarrotBossState::Beam)
			{
				CCarrotBase::CreateCarrotBeamProjectile();
				++mBeamCount;
			}
		}
	}

	CCarrotBase::ProcessBossLogic();

	return S_OK;
}

HRESULT CCarrotBase::Update(FLOAT DeltaTime)
{
	CSceneObject::Update(DeltaTime);

	// Idle 상태가 끝났고, 보스 인트로 애니메이션도 끝났다면,
	if (GetStateIdle() && mbIsCarrotBoss_Intro_AnimationEnd)
	{
		const ECarrotBossState::Type nextState = ComputeState();
		ApplyState(nextState);
	}

	if (m_State == ECarrotBossState::Type::Faint)
	{
		CCupHeadGameDataBase::DataAcess.bIsKnockOut = true;

		mFrontBeam_Eye_RenderPtr->SetEnable(FALSE);
		CCarrotBase::CarrotilleryProjectilesClear(true);
		CCarrotBase::CarrotBeamProjectilesClear(true);

		if (mBossExplosionTimer.IsReadyTime())
		{
			CCarrotBase::CreateBossExplosion(true);
		}

		// 1. 타이머 감소
		mShrinkTimer -= DeltaTime;

		if (mShrinkTimer < 0.0f)
		{
			if (mBossExplosionTimer.IsReadyTime())
			{
				CCarrotBase::CreateBossExplosion(true);
			}

			mCropTimer -= DeltaTime;
			// 3초 동안 1.0 -> 0.0 으로 줄어들게 계산
			mBaseBossRenderPtr->SinkWithCrop(DeltaTime, 100.0f, mAccumulatedSinkDist, 580.f);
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

			// 당근 보스 클리어 확인
			CCupHeadGameDataBase::DataAcess.bIsCarrotClear = true;

			CCarrotBase::CreateBossExplosion(false);

			// 보스 삭제
			CCarrotBase::BossDestroy(true);

			CCupHeadGameDataBase::DataAcess.bCFarmLevelClear = true;

			CCupHeadGameDataBase::DataAcess.AddClearCount(1);

		}
	}

	return S_OK;
}

HRESULT CCarrotBase::PostUpdate(FLOAT DeltaTime)
{
	CSceneObject::PostUpdate(DeltaTime);

	return S_OK;
}

HRESULT CCarrotBase::Collision(FLOAT DeltaTime)
{
	CSceneObject::Collision(DeltaTime);

	return S_OK;
}

HRESULT CCarrotBase::PreRender(FLOAT DeltaTime)
{
	CSceneObject::PreRender(DeltaTime);

	return S_OK;
}

HRESULT CCarrotBase::Render(FLOAT DeltaTime)
{
	CSceneObject::Render(DeltaTime);

	return S_OK;
}

HRESULT CCarrotBase::PostRender(FLOAT DeltaTime)
{
	CSceneObject::PostRender(DeltaTime);

	return S_OK;
}

CCarrotBase* CCarrotBase::Clone()
{
	return new CCarrotBase(*this);
}

HRESULT CCarrotBase::SceneDebugRender(FLOAT DeltaTime)
{
	CSceneObject::SceneDebugRender(DeltaTime);

#ifdef _DEBUG
	ImGui::Begin("CarrotBoss");
	ImGui::SliderFloat("Opacity", &mOpcity, 0.0f, 1.0f);
	ImGui::Text("CarrotBoss HPMax :  %d", mCarrotHpMax);
	ImGui::Text("CarrotBoss HP :  %d", mCarrotHp);
	ImGui::End();
#endif // _DEBUG

	return S_OK;
}

void CCarrotBase::OnTakingDamageBodyCollisionBegin(const Engine::FVector3D& HitPoint, Engine::CColliderBase* Dest)
{
	if (Dest->GetProfile()->mChannel == ECollisionChannel::PlayerAttack)
	{
		// 데미지를 1씩 준다잉
		CCarrotBase::TakeDamage(CCupHeadGameDataBase::DataAcess.mShareDamageValue);

		// 빨간색
		mBaseBossRenderPtr->SetTint(1.0f, 0.5f, 0.5f);
		// 투명도 낮춤
		mBaseBossRenderPtr->SetOpacity(0.7f);
	}

	if (Dest->GetProfile()->mChannel == ECollisionChannel::CPeashooter_EX)
	{
		// 데미지를 1씩 준다잉
		CCarrotBase::TakeDamage(CCupHeadGameDataBase::DataAcess.mPeashooter_EX_DamageValue);

		// 빨간색
		mBaseBossRenderPtr->SetTint(1.0f, 0.5f, 0.5f);
		// 투명도 낮춤
		mBaseBossRenderPtr->SetOpacity(0.7f);
	}

	if (Dest->GetProfile()->mChannel == ECollisionChannel::CSpread_EX)
	{
		// 데미지를 1씩 준다잉
		CCarrotBase::TakeDamage(CCupHeadGameDataBase::DataAcess.mSpread_EX_Damage_Value);

		// 빨간색
		mBaseBossRenderPtr->SetTint(1.0f, 0.5f, 0.5f);
		// 투명도 낮춤
		mBaseBossRenderPtr->SetOpacity(0.7f);
	}
}

void CCarrotBase::OnTakingDamageBodyCollisionOverlap(const Engine::FVector3D& HitPoint, Engine::CColliderBase* Dest)
{

}

void CCarrotBase::OnTakingDamageBodyCollisionEnd(Engine::CColliderBase* Dest)
{

}

void CCarrotBase::Boss_Intro_Animation_End()
{
	mbIsCarrotBoss_Intro_AnimationEnd = true;
	SetStateIdle(true);
}

void CCarrotBase::Boss_Intro_Animation_Notify()
{

}

void CCarrotBase::Boss_Idle_Animation_End()
{
	mbIsCarrotBoss_Idle_AnimationEnd = true;
	SetStateIdle(true);
}

void CCarrotBase::Boss_Idle_Animation_Notify()
{
	if (m_State == ECarrotBossState::Idle)
	{
		CCarrotBase::CreateCarrotilleryProjectile();
	}
}

void CCarrotBase::Boss_Beam_Idle_Animation_End()
{
	mbIsCarrot_Beam_Idle_AnimationEnd = true;
	SetStateIdle(true);
}

void CCarrotBase::Boss_Beam_Idle_Animation_Notify()
{

}

void CCarrotBase::Boss_Beam_Animation_End()
{
	mbIsCarrot_Beam_AnimationEnd = true;
	SetStateIdle(true);
}

void CCarrotBase::Boss_Beam_Animation_Notify()
{

}

void CCarrotBase::Boss_Front_Pit_End()
{
	// 끝났으면 Render를 안하고,
	mFrontPitRenderPtr->SetEnable(false);
	mFrontDirt_Idle_RenderPtr->SetEnable(true);
	mFrontPitDirtRenderPtr->SetEnable(true);
}

void CCarrotBase::Boss_Front_Pit_Notify()
{
	mbIsFrontFitAnimationEnd = true;
	mAnimation->ResetFrame();
}


void CCarrotBase::Boss_Front_Pit_Start_Notify()
{
	if (mAudio)
	{
		mAudio->Play("Carrot_Rise");
	}
}


void CCarrotBase::CarrotBossHP_Binding()
{
	mCarrotHp = mCarrotHpMax;
}

void CCarrotBase::ProcessBossLogic()
{
	if (mCarrotHp <= 0 && m_State != ECarrotBossState::Type::Faint)
	{
		ApplyState(ECarrotBossState::Type::Faint);
	}
}

void CCarrotBase::CreateCarrotilleryProjectile()
{
	// 인자 없이 씬 포인터만 넘기면 끝!
	auto projectile = CContentObjectSpawnPoint::SpawnCarrotillery(m_Scene);

	if (projectile)
	{
		mCarrotilleryProjectiles.push_back(projectile);
	}
}

void CCarrotBase::CreateCarrotBeamProjectile()
{
	// 인자 없이 씬 포인터만 넘기면 끝!

	auto projectile = CContentObjectSpawnPoint::SpawnCarrotBeam(m_Scene, mFrontBeam_Eye_RenderPtr->GetWorldPosition());

	if (projectile)
	{
		// 고정된 방향 설정
		projectile->SetFixedDirection(mFixedBeamDir);
		// 공유된 히트 플래그 설정
		projectile->SetSharedHitFlag(mSharedBeamHitFlag);

		mCarrotBeamProjectiles.push_back(projectile);

		if (mAudio)
		{
			mAudio->Play("Carrot_Beam");
		}
	}

}

ECarrotBossState::Type CCarrotBase::ComputeState()
{
	if (mVecState.empty())
	{
		return ECarrotBossState::Type::Idle;
	}

	size_t vecSize = mVecState.size();

	// 0번을 고르고,
	const ECarrotBossState::Type nextState = mVecState[SelectBossStateIndex];

	// 0 + 1, 1 + 1.. 벡터에 들어간 난수 차례대로 배출함.
	SelectBossStateIndex = (SelectBossStateIndex + 1) % vecSize;

	return nextState;
}

void CCarrotBase::ApplyState(ECarrotBossState::Type state)
{
	mbIsCarrotBoss_Idle_AnimationEnd = false;
	mbIsCarrot_Beam_Idle_AnimationEnd = false;
	mbIsCarrot_Beam_AnimationEnd = false;
	SetStateIdle(false);

	if (m_State == ECarrotBossState::Idle && state != ECarrotBossState::Idle)
	{
		if (mAudio)
		{
			mAudio->Stop("Carrot_Attack_Loop");
		}
	}

	// 죽음 상태로 전환 시 기존 상태 리셋 무시
	if (state == ECarrotBossState::Type::Faint)
	{
		m_PrevState = m_State;
		m_State = state;

		mShrinkTimer = CCupHeadGameDataBase::DataAcess.SHRINK_TIMER;
		mCropTimer = CCupHeadGameDataBase::DataAcess.CARROT_CROP_TIMER;
		mAccumulatedSinkDist = 0.0f; // 리셋

		// 이제 보스 본체 스케일만 해도 영향 받지 않는다. 후,, 더미 이용 잘 해야겠네..
		mBaseBossRenderPtr->SetRelativePos({ 0.0f, 60.f });
		mBaseBossRenderPtr->SetWorldScale({ 300.f, 580.f });
		mAnimation->ChangeAnimation("CARROT_FAINT");
		// 죽었을 때..
		mColliderBody->SetEnable(false);

		CAssetManager::Get_Instance()->GetSoundManager()->PlayOneShot("announcer_knockout_0004");
		CAssetManager::Get_Instance()->GetSoundManager()->PlayOneShot("knockout_bell");


		return;
	}

	if (m_State == state)
	{

		if (state == ECarrotBossState::Idle)
		{
			mAnimation->ResetFrame();
		}
		else if (state == ECarrotBossState::Idle_Beam)
		{
			mAnimation->ResetFrame();
		}
		else if (state == ECarrotBossState::Beam)
		{
			mAnimation->ResetFrame();
		}
	}

	m_PrevState = m_State;
	m_State = state;

	//1. 삼항연산자를 이용하는 방법
	state == ECarrotBossState::Type::Beam ? mFrontBeam_Eye_RenderPtr->SetEnable(true) : mFrontBeam_Eye_RenderPtr->SetEnable(false);

	// 이렇게도 할 수 있다..
	//mFrontBeam_Eye_RenderPtr->SetEnable(state == ECarrotBossState::Type::Beam);

	switch (state)
	{
	case ECarrotBossState::Idle:
	{

		mAnimation->ChangeAnimation("CARROT_IDLE");
		mAnimation->SetEndFunction("CARROT_IDLE", this, &CCarrotBase::Boss_Idle_Animation_End);
		mBaseBossRenderPtr->SetWorldScale({ 300.f, 520.f });

		if (mAudio)
		{
			// 이전 상태가 Idle이 아닐 때만(즉, 처음 Idle로 진입했을 때만) 재생
			if (m_PrevState != ECarrotBossState::Idle)
			{
				mAudio->Play("Carrot_Attack_Loop");
			}
		}

		break;
	}
	case ECarrotBossState::Idle_Beam:
	{
		mAnimation->ChangeAnimation("CARROT_BEAM_IDLE");
		mAnimation->SetEndFunction("CARROT_BEAM_IDLE", this, &CCarrotBase::Boss_Beam_Idle_Animation_End);
		mBaseBossRenderPtr->SetWorldScale({ 350.f, 570.f });

		if (mAudio)
		{
			// 빔 예비 동작 소리 재생
			mAudio->Play("Carrot_Attack_Start");
		}

		break;
	}
	case ECarrotBossState::Beam:
	{
		mAnimation->ChangeAnimation("CARROT_BEAM");
		mAnimation->SetEndFunction("CARROT_BEAM", this, &CCarrotBase::Boss_Beam_Animation_End);
		mBaseBossRenderPtr->SetWorldScale({ 350.f, 570.f });

		// 빔 공격 시작 시 방향 계산 및 히트 플래그 초기화
		auto pPlayer = m_Scene->FindObjectFromName<Engine::CSceneObject>("pCCupHeadPlayer");
		if (pPlayer)
		{
			mFixedBeamDir = CGameEngineMath::TargetTowards2D(
				mFixedBeamDir,
				mBaseBossRenderPtr->GetWorldPosition(),
				pPlayer->GetWorldPosition()
			);
		}
		else
		{
			mFixedBeamDir = { 0.0f, -1.0f, 0.0f };
		}

		// 새로운 공격 그룹을 위한 플래그 생성 (false로 초기화)
		mSharedBeamHitFlag = std::make_shared<bool>(false);

		break;
	}
	default:
	{

		break;
	}
	}
}

void CCarrotBase::TakeDamage(const int& _Damage)
{
	this->mCarrotHp -= _Damage;

	// HP가 0 또는 음수가 되면,
	if (mCarrotHp <= 0)
	{
		mCarrotHp = 0;
	}
}

void CCarrotBase::BossDestroy(const bool& _Active)
{
	if (_Active)
	{
		// 보스 삭제
		this->Destroy();
	}
}

void CCarrotBase::CreateBossExplosion(const bool& Active)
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

		// 300, 500
		CAssetManager::Get_Instance()->GetSoundManager()->PlayOneShot("explosion_boss_death_0001");
	}
}

void CCarrotBase::CarrotilleryProjectilesClear(bool active)
{
	if (active)
	{
		// 모든 유도탄 비활성화 또는 삭제
		for (auto& proj : mCarrotilleryProjectiles)
		{
			if (proj)
			{
				//proj->SetEnable(false); // 또는 proj->Destroy();
				proj->Destroy(); // 또는 proj->Destroy();
			}
		}
		mCarrotilleryProjectiles.clear();

		//// 보스 자신 삭제
		//this->Destroy();
	}
}

void CCarrotBase::CarrotBeamProjectilesClear(bool active)
{
	if (active)
	{
		// 모든 유도탄 비활성화 또는 삭제
		for (auto& proj : mCarrotBeamProjectiles)
		{
			if (proj)
			{
				//proj->SetEnable(false); // 또는 proj->Destroy();
				proj->Destroy(); // 또는 proj->Destroy();
			}
		}
		mCarrotBeamProjectiles.clear();

		//// 보스 자신 삭제
		//this->Destroy();
	}
}
