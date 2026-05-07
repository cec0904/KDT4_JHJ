#include "pch.h"
#include <Engine/CScene.h>
#include "CBasePotatoBossAttackBall.h"
#include "CBasePotatoBossParryBall.h"

#include "CBossExplosion.h"
#include "CPotatoBase.h"



USINGNAMESPACE(Engine)
USINGNAMESPACE(Client)

CPotatoBase::CPotatoBase()
	:CSceneObject()
{

}

CPotatoBase::CPotatoBase(const CPotatoBase& Prototype)
	:CSceneObject(Prototype)
{

}

CPotatoBase::CPotatoBase(CPotatoBase&& Prototype) noexcept
	:CSceneObject(Prototype)
{

}

CPotatoBase::~CPotatoBase()
{

}

BOOL CPotatoBase::Init()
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
	mBaseBossRenderPtr->SetWorldScale({ 527.f, 420.f });
	mBaseBossRenderPtr->SetZOrder(Engine::FarmZorder::BOSS_GROUND_BASE);

	mRoot->AddChild(mBaseBossRenderPtr);

	// 충돌체 보스 전체적인
	mColliderBody = CreateComponent<Engine::CColliderOBB2D>();
	mColliderBody->SetBoxSize({ 300.f, 500.f });
	mColliderBody->SetZOrder(Engine::Z_Order::Collider);
	mColliderBody->SetCollisionProfile("PotatoBossCollider");
	mBaseBossRenderPtr->AddChild(mColliderBody);

	mTakingDamageBodyface = CreateComponent<Engine::CColliderOBB2D>();
	mTakingDamageBodyface->SetBoxSize({ 50.f, 100.f });
	mTakingDamageBodyface->SetZOrder(Engine::Z_Order::Collider);
	mTakingDamageBodyface->SetRelativePos({ -50.0f, -100.0f });

	mTakingDamageBodyforehead = CreateComponent<Engine::CColliderOBB2D>();
	mTakingDamageBodyforehead->SetBoxSize({ 50.0f, 300.0f });
	mTakingDamageBodyforehead->SetZOrder(Engine::Z_Order::Collider);
	mTakingDamageBodyforehead->SetRelativePos({ 25.0f, 100.0f });

	mColliderBody->AddChild(mTakingDamageBodyface);
	mColliderBody->AddChild(mTakingDamageBodyforehead);

	// 애니메이션
	mAnimation = mBaseBossRenderPtr->CreateAnimation2D<Engine::CAnimation2D>();
	mAnimation->AddSequence("POTAO_INTRO", 1.2f, 1.0f, false, false);
	mAnimation->AddSequence("POTAO_IDLE", 0.7f, 1.0f, true, false);
	mAnimation->AddSequence("POTAO_ATTACK", 1.0f, 1.0f, true, false);
	mAnimation->AddSequence("POTAO_DEATH", 2.0f, 1.0f, true, false);
	mAnimation->AddSequence("POTAO_DEATH_FAINT", 1.0f, 1.0f, true, false);
	mAnimation->AddSequence("POTAO_DEATH_FAINT_LOOP", 1.0f, 1.0f, true, false);

	mAnimation->SetEndFunction("POTAO_INTRO", this, &CPotatoBase::Boss_Intro_Animation_End);
	mAnimation->AddNotify("POTAO_INTRO", 1, this, &CPotatoBase::Boss_Intro_Animation_Notify);


	// 앞쪽 구덩이
	mFrontPitRenderPtr = CreateComponent<Engine::CSpriteComponent>();
	mFrontPitRenderPtr->SetTexture("Tex_GreenBox", TEXT("Texture\\DebugImage\\GreenBox.png"));
	mFrontPitRenderPtr->SetPivot({ 0.5f, 0.5f });
	mFrontPitRenderPtr->SetOpacity(mOpcity);

	
	mFrontPitRenderPtr->SetWorldScale({ 685.1f, 420.0f });
	mFrontPitRenderPtr->SetRelativePos(0.0f, -20.0f);
	mFrontPitRenderPtr->SetZOrder(Engine::FarmZorder::BOSS_GROUND_FRONT);

	mRoot->AddChild(mFrontPitRenderPtr);

	mFrontPitAnimation = mFrontPitRenderPtr->CreateAnimation2D<Engine::CAnimation2D>();
	mFrontPitAnimation->AddSequence("GROUND_FRONT_INTRO", 1.0f, 1.0f, false, false);
	mFrontPitAnimation->SetEndFunction("GROUND_FRONT_INTRO", this, &CPotatoBase::Boss_Front_Pit_End);
	mFrontPitAnimation->AddNotify("GROUND_FRONT_INTRO", 7, this, &CPotatoBase::Boss_Front_Pit_Notify);
	mFrontPitAnimation->AddNotify("GROUND_FRONT_INTRO", 1, this, &CPotatoBase::Boss_Front_Pit_Start_Notify);


	// 뒤쪽 구덩이
	mFrontPitDirtRenderPtr = CreateComponent<Engine::CSpriteComponent>();
	mFrontPitDirtRenderPtr->SetTexture("Tex_Ground_Back_Idle", TEXT("Texture\\Level\\BossFarmLevel\\ground_back_idle.png"));
	mFrontPitDirtRenderPtr->SetPivot({ 0.5f, 0.5f });

	mFrontPitDirtRenderPtr->SetWorldScale({ 421.6f, 168.0f });
	mFrontPitDirtRenderPtr->SetRelativePos(0.0f, -150.0f);
	mFrontPitDirtRenderPtr->SetZOrder(Engine::FarmZorder::BOSS_GROUND_BACK);
	mFrontPitDirtRenderPtr->SetOpacity(1.0f);
	mFrontPitDirtRenderPtr->SetEnable(false);

	mRoot->AddChild(mFrontPitDirtRenderPtr);


	// 앞쪽 흙더미
	mFrontDirt_Idle_RenderPtr = CreateComponent<Engine::CSpriteComponent>();
	mFrontDirt_Idle_RenderPtr->SetTexture("Tex_Ground_Front_Idle", TEXT("Texture\\Level\\BossFarmLevel\\ground_front_idle.png"));
	mFrontDirt_Idle_RenderPtr->SetPivot({ 0.5f, 0.3f });

	// WorldScale
	mFrontDirt_Idle_RenderPtr->SetWorldScale({ 421.6f, 126.0f });
	mFrontDirt_Idle_RenderPtr->SetRelativePos(0.0f, -200.0f);
	mFrontDirt_Idle_RenderPtr->SetZOrder(Engine::FarmZorder::BOSS_GROUND_FRONT);
	mFrontDirt_Idle_RenderPtr->SetOpacity(1.0f);
	mFrontDirt_Idle_RenderPtr->SetEnable(false);

	mRoot->AddChild(mFrontDirt_Idle_RenderPtr);


	mBaseBossRenderPtr->SetEnable(false);

	// 패턴 집어넣기
	{
		mVecState.push_back(EPotatoBossState::Idle);
		mVecState.push_back(EPotatoBossState::BasicAttack);
		mVecState.push_back(EPotatoBossState::BasicAttack);
		mVecState.push_back(EPotatoBossState::BasicAttack);
		mVecState.push_back(EPotatoBossState::ParryAttack);
		mVecState.push_back(EPotatoBossState::Idle);
		mVecState.push_back(EPotatoBossState::Idle);
		mVecState.push_back(EPotatoBossState::Idle);
		mVecState.push_back(EPotatoBossState::Idle);
	}

	{
		mTakingDamageBodyface->SetCollisionBeginFunc(this, &CPotatoBase::OnTakingDamageBodyfaceCollisionBegin);
		mTakingDamageBodyface->SetCollisionOverlapFunc(this, &CPotatoBase::OnTakingDamageBodyfaceCollisionOverlap);
		mTakingDamageBodyface->SetCollisionEndFunc(this, &CPotatoBase::OnTakingDamageBodyfaceCollisionEnd);

		mTakingDamageBodyforehead->SetCollisionBeginFunc(this, &CPotatoBase::OnTakingDamageBodyforeheadCollisionBegin);
		mTakingDamageBodyforehead->SetCollisionOverlapFunc(this, &CPotatoBase::OnTakingDamageBodyforeheadCollisionOverlap);
		mTakingDamageBodyforehead->SetCollisionEndFunc(this, &CPotatoBase::OnTakingDamageBodyforeheadCollisionEnd);
	}

	{
		CPotatoBase::PotatoBossHP_Binding();
	}
	{
		mDamageEffectTimer.TimerInit(CCupHeadGameDataBase::DataAcess.DAMAGE_EFFECT_DURATION);
		mBossExplosionTimer.TimerInit(CCupHeadGameDataBase::DataAcess.BOSS_EXPLOSION_EFFECT_DURATION);
	}

	{
		mTakingDamageBodyface->SetCollisionProfile("PotatoBossTakingDamageCollider");
		mTakingDamageBodyforehead->SetCollisionProfile("PotatoBossTakingDamageCollider");

	}

	{
		mAudio = CreateComponent<Engine::CAudioComponent>();
		mAudio->AddSound("Potato_Rise", "potato_rise", false);
		mAudio->AddSound("Potato_Ball", "potato_ball", false);
		mAudio->AddSound("Potato_Snake", "potato_snake", false);

		
	}

	return TRUE;
}

BOOL CPotatoBase::Init(const char* FileName)
{
	CSceneObject::Init(FileName);

	return TRUE;
}

HRESULT CPotatoBase::PreUpdate(FLOAT DeltaTime)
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

	// 여기가 먼저 도니까 여기서 체크해도 되겠네
	CPotatoBase::ProcessBossLogic();

	return S_OK;
}

HRESULT CPotatoBase::Update(FLOAT DeltaTime)
{
	CSceneObject::Update(DeltaTime);


	// Idle 상태가 끝났고, 보스 인트로 애니메이션도 끝났다면,
	if (GetStateIdle() && mbIsPotatoBoss_Intro_AnimationEnd)
	{
		const EPotatoBossState::Type nextState = ComputeState();
		ApplyState(nextState);
	}

	if (m_State == EPotatoBossState::Death)
	{
		if (mBossExplosionTimer.IsReadyTime())
		{
			CPotatoBase::CreateBossExplosion(true);
		}

		// 1. 타이머 감소
		mShrinkTimer -= DeltaTime;
		
		if (mShrinkTimer < 0.0f)
		{
			/*if (mBossExplosionTimer.IsReadyTime())
			{
				CPotatoBase::CreateBossExplosion(true);
			}*/

			mCropTimer -= DeltaTime;
			// 3초 동안 1.0 -> 0.0 으로 줄어들게 계산
			mBaseBossRenderPtr->SinkWithCrop(DeltaTime, 100.0f, mAccumulatedSinkDist, 352.0f);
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

			// 감자 보스 클리어 확인
			CCupHeadGameDataBase::DataAcess.bIsPotatoClear = true;

			//CPotatoBase::CreateBossExplosion(false);
			// 보스 삭제
			CPotatoBase::BossDestroy(true);

		}
	}

	

	return S_OK;
}

HRESULT CPotatoBase::PostUpdate(FLOAT DeltaTime)
{
	CSceneObject::PostUpdate(DeltaTime);


	return S_OK;
}

HRESULT CPotatoBase::Collision(FLOAT DeltaTime)
{
	CSceneObject::Collision(DeltaTime);

	return S_OK;
}

HRESULT CPotatoBase::PreRender(FLOAT DeltaTime)
{
	CSceneObject::PreRender(DeltaTime);

	return S_OK;
}

HRESULT CPotatoBase::Render(FLOAT DeltaTime)
{
	CSceneObject::Render(DeltaTime);

	return S_OK;
}

HRESULT CPotatoBase::PostRender(FLOAT DeltaTime)
{
	CSceneObject::PostRender(DeltaTime);

	return S_OK;
}

CPotatoBase* CPotatoBase::Clone()
{
	return new CPotatoBase(*this);
}

HRESULT CPotatoBase::SceneDebugRender(FLOAT DeltaTime)
{
#ifdef _DEBUG
	ImGui::Begin("PotatoBoss");
	ImGui::SliderFloat("Opacity", &mOpcity, 0.0f, 1.0f);
	ImGui::Text("PotatoBoss HPMax :  %d", mPotatoHpMax);
	ImGui::Text("PotatoBoss HP :  %d", mPotatoHp);
	ImGui::End();
#endif // _DEBUG


	return S_OK;
}

EPotatoBossState::Type CPotatoBase::ComputeState()
{
	if (mVecState.empty())
	{
		return EPotatoBossState::Type::Idle;
	}

	size_t vecSize = mVecState.size();

	// 0번을 고르고,
	const EPotatoBossState::Type nextState = mVecState[SelectBossStateIndex];

	// 0 + 1, 1 + 1.. 벡터에 들어간 난수 차례대로 배출함.
	SelectBossStateIndex = (SelectBossStateIndex + 1) % vecSize;

	return nextState;
}

void CPotatoBase::ApplyState(EPotatoBossState::Type state)
{
	SetStateIdle(false);
	mbIsPotatoBoss_Idle_AnimationEnd = false;
	mbIsPotatoBoss_Attack_AnimationEnd = false;

	// 죽음 상태로 전환 시 기존 상태 리셋 무시
	if (state == EPotatoBossState::Death)
	{
		m_PrevState = m_State;
		m_State = state;

		mShrinkTimer = CCupHeadGameDataBase::DataAcess.SHRINK_TIMER;
		mCropTimer = CCupHeadGameDataBase::DataAcess.POTATO_CROP_TIMER;
		mAccumulatedSinkDist = 0.0f; // 리셋

		// 이제 보스 본체 스케일만 해도 영향 받지 않는다. 후,, 더미 이용 잘 해야겠네..
		mBaseBossRenderPtr->SetWorldScale({ 316.3f, 352.f });

		mAnimation->ChangeAnimation("POTAO_DEATH_FAINT_LOOP");
		// 죽었을 때..
		mTakingDamageBodyface->SetEnable(false);
		mTakingDamageBodyforehead->SetEnable(false);
		return;
	}

	if (m_State == state)
	{
		// 같은 상태라도 한 사이클을 끝냈으므로 프레임만 초기화해서 재생 유지
		if (state == EPotatoBossState::BasicAttack)
		{
			mAnimation->ResetFrame();

			// 총알 발사
			CPotatoBase::Create_PatatoBall();
		}
		else if (state == EPotatoBossState::ParryAttack)
		{
			mAnimation->ResetFrame();

			// 총알 발사
			CPotatoBase::Create_ParryBall();

		}
		else if(state == EPotatoBossState::Idle)
		{
			mAnimation->ResetFrame();
		}
		return;
	}

	m_PrevState = m_State;
	m_State = state;

	switch (state)
	{
	case EPotatoBossState::Idle:
	{
		mAnimation->ChangeAnimation("POTAO_IDLE");
		mAnimation->SetEndFunction("POTAO_IDLE", this, &CPotatoBase::Boss_Idle_Animation_End);

		break;
	}
	case EPotatoBossState::BasicAttack:
	{
		mAnimation->ChangeAnimation("POTAO_ATTACK");
		mAnimation->SetEndFunction("POTAO_ATTACK", this, &CPotatoBase::Boss_Attack_Animation_End);

		// 총알 발사
		CPotatoBase::Create_PatatoBall();
		

		break;
	}
	case EPotatoBossState::ParryAttack:
	{
		mAnimation->ChangeAnimation("POTAO_ATTACK");
		mAnimation->SetEndFunction("POTAO_ATTACK", this, &CPotatoBase::Boss_Attack_Animation_End);

		// 총알 발사
		CPotatoBase::Create_ParryBall();

		break;
	}
	default:
		break;
	}
}

void CPotatoBase::ProcessBossLogic()
{
	if (mPotatoHp <= 0 && m_State != EPotatoBossState::Death)
	{
		ApplyState(EPotatoBossState::Death);
	}
}

void CPotatoBase::Create_PatatoBall()
{
	if (mAudio)
	{
		mAudio->Play("Potato_Ball");
	}

	float OffsetX = 0.0f;
	float OffsetY = -140.0f;

	// 3. CPeashooter 불렛을 만들어주고, 계산된 오프셋을 더해준다.
	CBasePotatoBossAttackBall* bullet = m_Scene->CreateObj<CBasePotatoBossAttackBall>("CBossAttackBall");
	bullet->SetName("CBossAttackBall");
	bullet->SetZOrder(Engine::FarmZorder::BOSS_BULLET);
	bullet->GetRootComponent()->SetWorldPos(
		mRootComponent->GetWorldPosition().x + OffsetX,
		mRootComponent->GetWorldPosition().y + OffsetY
	);
}


void CPotatoBase::Create_ParryBall()
{
	if (mAudio)
	{
		mAudio->Play("Potato_Snake");
	}

	float OffsetX = 0.0f;
	float OffsetY = -140.0f;

	// 3. CPeashooter 불렛을 만들어주고, 계산된 오프셋을 더해준다.
	CBasePotatoBossParryBall* bullet = m_Scene->CreateObj<CBasePotatoBossParryBall>("CBossParryBall");
	bullet->SetName("CBossParryBall");
	bullet->SetZOrder(Engine::FarmZorder::BOSS_BULLET);
	bullet->GetRootComponent()->SetWorldPos(
		mRootComponent->GetWorldPosition().x + OffsetX,
		mRootComponent->GetWorldPosition().y + OffsetY
	);
}

void CPotatoBase::Boss_Intro_Animation_End()
{

	mbIsPotatoBoss_Intro_AnimationEnd = true;
	SetStateIdle(true);

}

void CPotatoBase::Boss_Intro_Animation_Notify()
{
	
}

void CPotatoBase::Boss_Front_Pit_End()
{
	// 끝났으면 Render를 안하고,
	mFrontPitRenderPtr->SetEnable(false);
	mFrontDirt_Idle_RenderPtr->SetEnable(true);
	mFrontPitDirtRenderPtr->SetEnable(true);
}

// 구덩이 애니메이션은 7프레임부터,
void CPotatoBase::Boss_Front_Pit_Notify()
{
	// 구덩이 애니메이션이 끝났다는 것을 알려주고,
	mbIsFrontFitAnimationEnd = true;
	mAnimation->ResetFrame();
}

void CPotatoBase::Boss_Front_Pit_Start_Notify()
{
	if (mAudio)
	{
		mAudio->Play("Potato_Rise");
	}
}

void CPotatoBase::Boss_Attack_Animation_End()
{
	mbIsPotatoBoss_Attack_AnimationEnd = true;
	SetStateIdle(true);
}

// 공격 애니메이션 설정할떄 즉 타이밍 때 호출되는 함수
void CPotatoBase::Boss_Attack_Animation_Notify()
{

}

void CPotatoBase::Boss_Idle_Animation_End()
{
	mbIsPotatoBoss_Idle_AnimationEnd = true;
	SetStateIdle(true);
}

void CPotatoBase::Boss_Idle_Animation_Notify()
{

}

// 충돌 처리
void CPotatoBase::OnTakingDamageBodyfaceCollisionBegin(const Engine::FVector3D& HitPoint, Engine::CColliderBase* Dest)
{
	if (Dest->GetProfile()->mChannel == ECollisionChannel::PlayerAttack)
	{
		// 데미지를 1씩 준다잉
		CPotatoBase::TakeDamage(CCupHeadGameDataBase::DataAcess.mShareDamageValue);

		// 빨간색
		mBaseBossRenderPtr->SetTint(1.0f, 0.5f, 0.5f);
		// 투명도 낮춤
		mBaseBossRenderPtr->SetOpacity(0.7f);           
	}

	if (Dest->GetProfile()->mChannel == ECollisionChannel::CPeashooter_EX)
	{
		// 데미지를 1씩 준다잉
		CPotatoBase::TakeDamage(CCupHeadGameDataBase::DataAcess.mPeashooter_EX_DamageValue);

		// 빨간색
		mBaseBossRenderPtr->SetTint(1.0f, 0.5f, 0.5f);
		// 투명도 낮춤
		mBaseBossRenderPtr->SetOpacity(0.7f);
	}

	if (Dest->GetProfile()->mChannel == ECollisionChannel::CSpread_EX)
	{
		// 데미지를 1씩 준다잉
		CPotatoBase::TakeDamage(CCupHeadGameDataBase::DataAcess.mSpread_EX_Damage_Value);

		// 빨간색
		mBaseBossRenderPtr->SetTint(1.0f, 0.5f, 0.5f);
		// 투명도 낮춤
		mBaseBossRenderPtr->SetOpacity(0.7f);
	}
}

void CPotatoBase::OnTakingDamageBodyfaceCollisionOverlap(const Engine::FVector3D& HitPoint, Engine::CColliderBase* Dest)
{

}

void CPotatoBase::OnTakingDamageBodyfaceCollisionEnd(Engine::CColliderBase* Dest)
{
	
}

void CPotatoBase::OnTakingDamageBodyforeheadCollisionBegin(const Engine::FVector3D& HitPoint, Engine::CColliderBase* Dest)
{
	if (Dest->GetProfile()->mChannel == ECollisionChannel::PlayerAttack)
	{
		// 데미지를 1씩 준다잉
		CPotatoBase::TakeDamage(CCupHeadGameDataBase::DataAcess.PLAYER_DAMAGE);

		// 빨간색
		mBaseBossRenderPtr->SetTint(1.0f, 0.5f, 0.5f);
		// 투명도 낮춤
		mBaseBossRenderPtr->SetOpacity(0.7f);         
	}

	if (Dest->GetProfile()->mChannel == ECollisionChannel::CPeashooter_EX)
	{
		// 데미지를 1씩 준다잉
		CPotatoBase::TakeDamage(CCupHeadGameDataBase::DataAcess.mPeashooter_EX_DamageValue);

		// 빨간색
		mBaseBossRenderPtr->SetTint(1.0f, 0.5f, 0.5f);
		// 투명도 낮춤
		mBaseBossRenderPtr->SetOpacity(0.7f);
	}

	if (Dest->GetProfile()->mChannel == ECollisionChannel::CSpread_EX)
	{
		// 데미지를 1씩 준다잉
		CPotatoBase::TakeDamage(CCupHeadGameDataBase::DataAcess.mSpread_EX_Damage_Value);

		// 빨간색
		mBaseBossRenderPtr->SetTint(1.0f, 0.5f, 0.5f);
		// 투명도 낮춤
		mBaseBossRenderPtr->SetOpacity(0.7f);
	}
}

void CPotatoBase::OnTakingDamageBodyforeheadCollisionOverlap(const Engine::FVector3D& HitPoint, Engine::CColliderBase* Dest)
{

}

void CPotatoBase::OnTakingDamageBodyforeheadCollisionEnd(Engine::CColliderBase* Dest)
{

}

void CPotatoBase::PotatoBossHP_Binding()
{
	mPotatoHp = mPotatoHpMax;
}

void CPotatoBase::TakeDamage(const int& _Damage)
{
	this->mPotatoHp -= _Damage;

	// HP가 0 또는 음수가 되면,
	if (mPotatoHp <= 0)
	{
		mPotatoHp = 0;
	}
}

void CPotatoBase::BossDestroy(const bool& _Active)
{
	if (_Active)
	{
		// 보스 삭제
		this->Destroy();
	}
}

void CPotatoBase::CreateBossExplosion(const bool& Active)
{
	if (Active)
	{
		// 먼지 이펙트 생성
		CBossExplosion* pBossExplosion = m_Scene->CreateObj<CBossExplosion>("BossExplosion");
		pBossExplosion->SetZOrder(Engine::Z_Order::Effect);

		// 위치 설정 (플레이어 발밑)
		FVector3D TargetPos = mBaseBossRenderPtr->GetWorldPosition();

		const float RandomPosX = CGameEngineRandom::MainRandom.RandomFloat(0.0f, 100.f);
		const float RandomPosY = CGameEngineRandom::MainRandom.RandomFloat(0.0f, 400.f);

		TargetPos.x -= RandomPosX; // 발밑으로 위치 조정
		TargetPos.y -= RandomPosY; // 발밑으로 위치 조정
		pBossExplosion->SetWorldPos(TargetPos);
		pBossExplosion->SetWorldScale(680.0f, 780.f);

		ASSET_MGR->GetSoundManager()->PlayOneShot("explosion_boss_death_0001");

		// 300, 500
	}
}


