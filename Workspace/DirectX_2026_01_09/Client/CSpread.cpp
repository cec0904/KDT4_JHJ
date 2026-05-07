#include "pch.h"
#include <Engine/CScene.h>

#include "CSpreadDeathEffect.h"
#include "CSpreadHitEffect.h"
#include "CSpread.h"

CSpread::CSpread()
	:CSceneObject()
{
}

CSpread::CSpread(const CSpread& Prototype)
	:CSceneObject(Prototype)
{
}

CSpread::CSpread(CSpread&& Prototype) noexcept
	:CSceneObject(Prototype)
{
}

CSpread::~CSpread()
{
}

BOOL CSpread::Init()
{
	__super::Init();

	mRoot = CreateComponent<CSpriteComponent>();
	mBody = CreateComponent<CColliderOBB2D>();
	mMovement = CreateComponent<CMovementComponent>();

	mRoot->SetTexture("Wallnut", TEXT("Texture/Wallnut.png"), 0);
	mRoot->SetTint(1.0f, 1.0f, 1.0f);
	mRoot->SetOpacity(1.0f);
	mRoot->SetWorldScale(fWidth, fHeight, 1.f);
	mRoot->SetPivot(+0.5f, +0.5f);
	mRoot->SetZOrder(Engine::Z_Order::CPeashooter);

	SetRootComponent(mRoot);

	mRoot->AddChild(mBody);
	mBody->SetBoxSize(10.0f, 10.f);
	mBody->SetCollisionProfile("PlayerAttack");
	mBody->SetCollisionBeginFunc<CSpread>(this, &CSpread::CollisionSpread);
	mBody->SetZOrder(Engine::Z_Order::Collider);

	mMovement->SetUpdateComponent(mRoot);
	mMovement->SetMoveSpeed(mSpeed);
	mMovement->SetVelocityInit(false);

	mAnimation = mRoot->CreateAnimation2D<CAnimation2D>();
	mAnimation->AddSequence("CCupHead_Spread_Loop", 0.7f, 1.0f, true, false);


	// 나중에 수정할 예정
	mBody->SetCollisionProfile("PEASHOT_BULLET");

	mLifeTimer.TimerInit(CCupHeadGameDataBase::DataAcess.m_SpreadLifeTime);

	return TRUE;
}

HRESULT CSpread::Update(FLOAT DeltaTime)
{
	__super::Update(DeltaTime);

	// 스프라이트를 발사 각도에 맞춰 회전
	mRoot->SetWorldRotationZ(mAngle);

	// 방향 벡터로 이동
	mMovement->SetMove(mDirection);
	mMovement->SetMoveSpeed(mSpeed);

	mLifeTimer.UpdateTime(DeltaTime);

	if (mLifeTimer.IsReadyTime())
	{
		this->Destroy();
	}

	return S_OK;
}

void CSpread::CollisionSpread(const FVector3D& HitPoint, CColliderBase* Dest)
{
	//Dest->GetOwner()->Damage(1.f, this);

	CSpread::CreateSpreadDeathEffect(HitPoint);
	CSpread::CreateSpreadHitEffect(HitPoint);

	Destroy();
}

void CSpread::CreateSpreadDeathEffect(const FVector3D& HitPoint)
{
	CSpreadDeathEffect* Effect = m_Scene->CreateObj<CSpreadDeathEffect>("SpreadDeathEffect");
	
	Effect->SetAnimation("Spread_Death", 0.3f, 1.0f, false, false);
	Effect->SetWorldPos(HitPoint);
	Effect->SetWorldScale(512.f, 512.f);
}

void CSpread::CreateSpreadHitEffect(const FVector3D& HitPoint)
{
	CSpreadHitEffect* Effect = m_Scene->CreateObj<CSpreadHitEffect>("CSpreadHitEffect");

	Effect->SetAnimation("Spread_Death_Enemyhit", 0.3f, 1.0f, false, false);
	Effect->SetWorldPos(HitPoint);
	Effect->SetWorldScale(512.f, 512.f);
}

void Client::CSpread::SetBulletDirection(float angleInDegrees)
{
	mAngle = angleInDegrees;
	float rad = angleInDegrees * (XM_PIDIV180);
	mDirection.x = cosf(rad);
	mDirection.y = sinf(rad);
	mDirection.z = 0.0f;
}

void Client::CSpread::SetBulletDirection(const FVector3D& dir)
{
	mDirection = dir;
	mDirection.Normalize();
}
