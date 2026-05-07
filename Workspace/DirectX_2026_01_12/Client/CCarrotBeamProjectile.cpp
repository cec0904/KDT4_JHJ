#include "pch.h"
#include <Engine/CScene.h>
#include "CCarrotBeamProjectile.h"

USINGNAMESPACE(Engine)
USINGNAMESPACE(Client)

CCarrotBeamProjectile::CCarrotBeamProjectile()
	: CSceneObject()
{
}

CCarrotBeamProjectile::CCarrotBeamProjectile(const CCarrotBeamProjectile& Prototype)
	: CSceneObject(Prototype)
{
}

CCarrotBeamProjectile::CCarrotBeamProjectile(CCarrotBeamProjectile&& Prototype) noexcept
	: CSceneObject(Prototype)
{
}

CCarrotBeamProjectile::~CCarrotBeamProjectile()
{
}

BOOL CCarrotBeamProjectile::Init()
{
	CSceneObject::Init();

	mRoot = CreateComponent<CSceneComponent>();
	SetRootComponent(mRoot);

	mRoot->SetZOrder(Engine::FarmZorder::BOSS_BULLET);


	mRenderer = CreateComponent<CSpriteComponent>();
	mRenderer->SetPivot(0.5f, 0.5f);
	mRenderer->SetWorldScale({ 100.f, 150.f });
	mRenderer->SetZOrder(Engine::FarmZorder::BOSS_BULLET);
	mRoot->AddChild(mRenderer);


	mCollider = CreateComponent<CColliderOBB2D>();
	mCollider->SetBoxSize({ 50.f, 80.f });
	mCollider->SetZOrder(Engine::FarmZorder::COLLIDER);

	// 충돌 함수 바인딩
	mCollider->SetCollisionBeginFunc<CCarrotBeamProjectile>(this, &CCarrotBeamProjectile::OnCollisionBegin);
	mCollider->SetCollisionOverlapFunc<CCarrotBeamProjectile>(this, &CCarrotBeamProjectile::OnCollisionOverlap);
	mCollider->SetCollisionEndFunc<CCarrotBeamProjectile>(this, &CCarrotBeamProjectile::OnCollisionEnd);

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

	mAnimation->AddSequence("CARROT_BEAM_SHOOTING", 1.0f, 1.0f, false, false);
	mAnimation->ChangeAnimation("CARROT_BEAM_SHOOTING");

	mDirection = { 0.0f, -1.0f, 0.0f };
	mDirection.Normalize();

	mDamageEffectTimer.TimerInit(CCupHeadGameDataBase::DataAcess.CarrotilleryProjectile_DAMAGE_EFFECT_DURATION);

	SetLifeTime(5.0f);

	{
		mCollider->SetCollisionProfile("CarrotBeamProjectile");
	}

	return TRUE;
}

HRESULT CCarrotBeamProjectile::PreUpdate(FLOAT DeltaTime)
{
	CSceneObject::PreUpdate(DeltaTime);

	return S_OK;
}

HRESULT CCarrotBeamProjectile::Update(FLOAT DeltaTime)
{
	CSceneObject::Update(DeltaTime);

	mMovement->SetMove(mDirection);
	mMovement->SetMoveSpeed(mSpeed);


	return S_OK;
}

CCarrotBeamProjectile* CCarrotBeamProjectile::Clone()
{
	return new CCarrotBeamProjectile(*this);
}
void CCarrotBeamProjectile::SetTarget(Engine::CSceneObject* _Target)
{
	mTarget = _Target;
}

void CCarrotBeamProjectile::SetSpeed(float Speed)
{
	mSpeed = Speed;
}

void CCarrotBeamProjectile::SetDirection()
{
	mDirection = CGameEngineMath::TargetTowards2D(
		mDirection,
		mRoot->GetWorldPosition(),
		mTarget->GetWorldPosition()
	);
}

void CCarrotBeamProjectile::SetFixedDirection(const Engine::FVector3D& Dir)
{
	mDirection = Dir;
}

void CCarrotBeamProjectile::SetSharedHitFlag(std::shared_ptr<bool> Flag)
{
	mSharedHitFlag = Flag;
}

void CCarrotBeamProjectile::OnCollisionBegin(const Engine::FVector3D& HitPoint, Engine::CColliderBase* Dest)
{

}

void CCarrotBeamProjectile::OnCollisionOverlap(const Engine::FVector3D& HitPoint, Engine::CColliderBase* Dest)
{

}

void CCarrotBeamProjectile::OnCollisionEnd(Engine::CColliderBase* Dest)
{

}

bool CCarrotBeamProjectile::TryApplyDamage()
{
	if (mSharedHitFlag && (*mSharedHitFlag))
	{
		return false;
	}

	if (mSharedHitFlag)
	{
		(*mSharedHitFlag) = true;
	}

	return true;
}
