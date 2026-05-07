#include "pch.h"
#include <Engine/CScene.h>

#include "CPeashooter.h"
#include "CPeashotDeathEffect.h"
#include "CPeashooter_EX.h"

CPeashooter::CPeashooter()
	:CSceneObject()
{
}

CPeashooter::CPeashooter(const CPeashooter& Prototype)
	:CSceneObject(Prototype)
{
}

CPeashooter::CPeashooter(CPeashooter&& Prototype) noexcept
	:CSceneObject(Prototype)
{
}

CPeashooter::~CPeashooter()
{
}

void CPeashooter::SetBasicBulletCollisionProfile(const std::string& Name)
{
}

BOOL CPeashooter::Init()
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
	mBody->SetCollisionBeginFunc<CPeashooter>(this, &CPeashooter::CollisionCPeashooter);
	mBody->SetZOrder(Engine::Z_Order::Collider);

	mMovement->SetUpdateComponent(mRoot);
	mMovement->SetMoveSpeed(mSpeed);
	mMovement->SetVelocityInit(false);
	this->SetLifeTime(fLifeTime);

	mAnimation = mRoot->CreateAnimation2D<CAnimation2D>();
	mAnimation->AddSequence("PEASHOT", 0.7f, 1.0f, true, false);

	mBody->SetCollisionProfile("PEASHOT_BULLET");

	return TRUE;
}

HRESULT CPeashooter::Update(FLOAT DeltaTime)
{
	__super::Update(DeltaTime);

	// 스프라이트를 발사 각도에 맞춰 회전
	mRoot->SetWorldRotationZ(mAngle);

	// 방향 벡터로 이동
	mMovement->SetMove(mDirection);
	mMovement->SetMoveSpeed(mSpeed);

	return S_OK;
}

void CPeashooter::CollisionCPeashooter(const FVector3D& HitPoint, CColliderBase* Dest)
{
	CPeashooter::CreatePeashotDeathEffect(HitPoint);

	this->Destroy();
}

void CPeashooter::CreatePeashotDeathEffect(const FVector3D& HitPoint)
{
	CPeashotDeathEffect* Effect = m_Scene->CreateObj<CPeashotDeathEffect>("PeashotDeathEffect");

	Effect->SetAnimation("PEASHOT_DEATH_EFFECT", 0.3f, 1.0f, false, false);
	Effect->SetWorldPos(HitPoint);
	Effect->SetWorldScale(100.f, 100.f);
}

void Client::CPeashooter::SetBulletDirection(float angleInDegrees)
{
	mAngle = angleInDegrees;
	float rad = angleInDegrees * (XM_PI / 180.0f);
	mDirection.x = cosf(rad);
	mDirection.y = sinf(rad);
	mDirection.z = 0.0f;
}

void Client::CPeashooter::SetBulletDirection(const FVector3D& dir)
{
	mDirection = dir;
	mDirection.Normalize();
}
