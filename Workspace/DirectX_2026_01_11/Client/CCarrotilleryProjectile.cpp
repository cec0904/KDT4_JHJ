#include "pch.h"
#include <Engine/CScene.h>
#include "CCarrotilleryProjectile.h"

USINGNAMESPACE(Engine)
USINGNAMESPACE(Client)

Client::CCarrotilleryProjectile::CCarrotilleryProjectile()
	: CSceneObject()
{

}

Client::CCarrotilleryProjectile::CCarrotilleryProjectile(const CCarrotilleryProjectile& Prototype)
	: CSceneObject(Prototype)
{

}

Client::CCarrotilleryProjectile::CCarrotilleryProjectile(CCarrotilleryProjectile&& Prototype) noexcept
	: CSceneObject(Prototype)
{

}

Client::CCarrotilleryProjectile::~CCarrotilleryProjectile()
{

}

BOOL CCarrotilleryProjectile::Init()
{
	CSceneObject::Init();

	mRoot = CreateComponent<CSceneComponent>();
	SetRootComponent(mRoot);

	mRoot->SetZOrder(Engine::FarmZorder::BOSS_BULLET);


	mRenderer = CreateComponent<CSpriteComponent>();
	mRenderer->SetPivot(0.5f, 0.5f);
	mRenderer->SetWorldScale({ 100.f, 150.f });
	mRenderer->SetZOrder(Engine::FarmZorder::BOSS_BULLET);
	mRenderer->SetTexture("Tex_GreenBox", TEXT("Texture\\DebugImage\\GreenBox.png"));
	mRoot->AddChild(mRenderer);


	mCollider = CreateComponent<CColliderOBB2D>();
	mCollider->SetBoxSize({ 50.f, 80.f });

	mCollider->SetZOrder(Engine::FarmZorder::COLLIDER);
	mRenderer->AddChild(mCollider);

	mCollider->SetCollisionProfile("CarrotilleryProjectile");

	mCollider->SetCollisionBeginFunc(this, &CCarrotilleryProjectile::OnCollisionBegin);
	mRenderer->AddChild(mCollider);

	mMovement = CreateComponent<CMovementComponent>();

	mMovement->SetUpdateComponent(mRoot); 
	// 속도 설정
	mMovement->SetMoveSpeed(mSpeed);  
	// 속도 초기화X
	mMovement->SetVelocityInit(false);

	if (m_Scene)
	{
		mTarget = m_Scene->FindObjectFromName<Engine::CSceneObject>("pCCupHeadPlayer");
	}

	// 애니메이션 설정
	mAnimation = mRenderer->CreateAnimation2D<CAnimation2D>();

	// ONION_ATTACK 애니메이션 등록
	mAnimation->AddSequence("CARROTILLERY", 0.5f, 1.0f, true, false);
	mAnimation->ChangeAnimation("CARROTILLERY");

	float randomX = CGameEngineRandom::MainRandom.RandomFloat(-0.8f, 0.8f);
	mDirection = { randomX, -1.0f, 0.0f };
	mDirection.Normalize();

	mHomingTimer.TimerInit(CCupHeadGameDataBase::DataAcess.mCarrotilleryProjectileHomingTimer);
	mIsHoming = true;

	mAnimation->AddSequence("CARROTILLERY_DEATH", 1.0f, 1.0f, false, false);
	mAnimation->SetEndFunction("CARROTILLERY_DEATH", this, &CCarrotilleryProjectile::OnExplodeAnimationEnd);

	mDamageEffectTimer.TimerInit(CCupHeadGameDataBase::DataAcess.CarrotilleryProjectile_DAMAGE_EFFECT_DURATION);

	{
		mAudio = CreateComponent<Engine::CAudioComponent>();
		mAudio->AddSound("Carrot_Proj_Explode_1", "carrot_proj_explode_1", false);
		mAudio->AddSound("Carrot_Proj_Explode_2", "carrot_proj_explode_2", false);
		mAudio->AddSound("Carrot_Proj_Explode_3", "carrot_proj_explode_3", false);
		mAudio->AddSound("Carrot_Proj_Explode_4", "carrot_proj_explode_4", false);
	}

	return TRUE;
}

HRESULT CCarrotilleryProjectile::PreUpdate(FLOAT DeltaTime)
{
	CSceneObject::PreUpdate(DeltaTime);

	// CoolDownTimer 돌려주고,
	mDamageEffectTimer.UpdateTime(DeltaTime);

	if (mDamageEffectTimer.IsReadyTime())
	{
		mRenderer->SetTint(1.0f, 1.0f, 1.0f);  // 기본 색상
		mRenderer->SetOpacity(1.0f);            // 완전 불투명
	}

	return S_OK;
}

HRESULT CCarrotilleryProjectile::Update(FLOAT DeltaTime)
{
	CSceneObject::Update(DeltaTime);

	if (mIsExploding)
	{
		return S_OK;
	}

	if (mIsHoming)
	{
		mHomingTimer.UpdateTime(DeltaTime);

		if (mHomingTimer.IsReadyTime())
		{
			mIsHoming = false;
		}

		
		if (mTarget && mRoot->GetWorldPosition().y < mTarget->GetWorldPosition().y)
		{
			mIsHoming = false;
		}

		if (mIsHoming && mTarget)
		{
			mDirection = CGameEngineMath::RotateTowards2D(
				mDirection,
				mRoot->GetWorldPosition(),
				mTarget->GetWorldPosition(),
				mTurnSpeed,
				DeltaTime
			);
		}
	}

	mMovement->SetMove(mDirection);
	mMovement->SetMoveSpeed(mSpeed);

	float currentAngle = atan2(mDirection.y, mDirection.x);
	float degreeAngle = DirectX::XMConvertToDegrees(currentAngle);

	mRenderer->SetWorldRotationZ(degreeAngle + 90.0f);

	if (mRoot->GetWorldPosition().y < mDestroyYPos)
	{
		
		CCarrotilleryProjectile::CreateExplode();
	}

	return S_OK;
}


Client::CCarrotilleryProjectile* CCarrotilleryProjectile::Clone()
{
	return new CCarrotilleryProjectile(*this);
}

void CCarrotilleryProjectile::SetTarget(Engine::CSceneObject* _Target)
{
	mTarget = _Target;
}

void CCarrotilleryProjectile::SetSpeed(float Speed)
{
	mSpeed = Speed;
}

void CCarrotilleryProjectile::SetDestroyYPos(float YPos)
{
	mDestroyYPos = YPos;
}

void CCarrotilleryProjectile::CreateExplode()
{
	if (mIsExploding)
	{

		return;
	}

	const size_t IndexCnt = CGameEngineRandom::MainRandom.RandomInt(0, 3);

	if (0 == IndexCnt)
	{
		mAudio->Play("Carrot_Proj_Explode_1");
	}
	else if (1 == IndexCnt)
	{
		mAudio->Play("Carrot_Proj_Explode_2");
	}
	else if (2 == IndexCnt)
	{
		mAudio->Play("Carrot_Proj_Explode_3");
	}
	else if (3 == IndexCnt)
	{
		mAudio->Play("Carrot_Proj_Explode_4");
	}

	mIsExploding = true;

	mSpeed = 0.0f;
	mMovement->SetMoveSpeed(0.0f);

	if (mCollider)
	{
		mCollider->SetEnable(false);
	}

	mRenderer->SetWorldRotationZ(0.0f);
	mRenderer->SetWorldScale(350.0f, 350.0f);
	mAnimation->ChangeAnimation("CARROTILLERY_DEATH");
}

void CCarrotilleryProjectile::OnExplodeAnimationEnd()
{
	this->Destroy();
}

void CCarrotilleryProjectile::OnCollisionBegin(const Engine::FVector3D& HitPoint, Engine::CColliderBase* Dest)
{
	// 이미 폭발 중이면 무시
	if (mIsExploding)
	{
		return;
	}

	if (Dest->GetProfile()->mChannel == ECollisionChannel::PlayerAttack)
	{
		CCarrotilleryProjectile::SetMinusHp(CCupHeadGameDataBase::DataAcess.mShareDamageValue);

		if (mHp <= 0)
		{
			CreateExplode();
		}
		else
		{
			// Tint
			mRenderer->SetTint(1.0f, 0.0f, 0.0f);
			// 투명도 낮춤
			mRenderer->SetOpacity(1.0f);
		}
	}

	if (Dest->GetProfile()->mChannel == ECollisionChannel::CPeashooter_EX)
	{
		CCarrotilleryProjectile::SetMinusHp(CCupHeadGameDataBase::DataAcess.mPeashooter_EX_DamageValue);

		if (mHp <= 0)
		{
			CreateExplode();
		}
		else
		{
			// Tint
			mRenderer->SetTint(1.0f, 0.0f, 0.0f);
			// 투명도 낮춤
			mRenderer->SetOpacity(1.0f);
		}
	}


	if (Dest->GetProfile()->mChannel == ECollisionChannel::CSpread_EX)
	{
		CCarrotilleryProjectile::SetMinusHp(CCupHeadGameDataBase::DataAcess.mSpread_EX_Damage_Value);

		if (mHp <= 0)
		{
			CreateExplode();
		}
		else
		{
			// Tint
			mRenderer->SetTint(1.0f, 0.0f, 0.0f);
			// 투명도 낮춤
			mRenderer->SetOpacity(1.0f);
		}
	}
}