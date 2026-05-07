#include "pch.h"
#include <Engine/CScene.h>

#include "CPeashot_Ex_DeathEffect.h"

#include "CPeashooter_EX.h"

USINGNAMESPACE(Engine)
USINGNAMESPACE(Client)

CPeashooter_EX::CPeashooter_EX()
	: CSceneObject()
{

}

CPeashooter_EX::CPeashooter_EX(const CPeashooter_EX& Prototype)
	: CSceneObject(Prototype)
	, mSpeed(Prototype.mSpeed)
	, mDirection(Prototype.mDirection)
	, mAngle(Prototype.mAngle)
	, mfWidth(Prototype.mfWidth)
	, mfHeight(Prototype.mfHeight)
	, mfLifeTime(Prototype.mLifeTime)
{

}

CPeashooter_EX::CPeashooter_EX(CPeashooter_EX&& Prototype) noexcept
	: CSceneObject(Prototype)
	, mSpeed(Prototype.mSpeed)
	, mDirection(Prototype.mDirection)
	, mAngle(Prototype.mAngle)
	, mfWidth(Prototype.mfWidth)
	, mfHeight(Prototype.mfHeight)
	, mfLifeTime(Prototype.mLifeTime)
{

}

CPeashooter_EX::~CPeashooter_EX()
{

}

BOOL CPeashooter_EX::Init()
{
	CSceneObject::Init();

	mRoot = CreateComponent<CSpriteComponent>();
	mBody = CreateComponent<CColliderSphere2D>();
	mMovement = CreateComponent<CMovementComponent>();

	mRoot->SetTexture("Wallnut", TEXT("Texture/Wallnut.png"), 0);
	mRoot->SetTint(1.0f, 1.0f, 1.0f);
	mRoot->SetOpacity(1.0f);
	mRoot->SetWorldScale(mfWidth, mfHeight, 1.f);
	mRoot->SetPivot(+0.5f, +0.5f);
	mRoot->SetZOrder(Engine::Z_Order::CPeashooter_EX);

	SetRootComponent(mRoot);

	mRoot->AddChild(mBody);
	mBody->SetRadius(40.0f);
	mBody->SetCollisionBeginFunc<CPeashooter_EX>(this, &CPeashooter_EX::CollisionCPeashooter_EX_Begin);
	mBody->SetCollisionOverlapFunc<CPeashooter_EX>(this, &CPeashooter_EX::CollisionCPeashooter_EX_Overlap);
	mBody->SetCollisionEndFunc<CPeashooter_EX>(this, &CPeashooter_EX::CollisionCPeashooter_EX_End);
	mBody->SetZOrder(Engine::Z_Order::Collider);
	mBody->SetRelativePos({ 50.0f, 0.0f });

	mMovement->SetUpdateComponent(mRoot);
	mMovement->SetMoveSpeed(mSpeed);
	mMovement->SetVelocityInit(false);
	this->SetLifeTime(mfLifeTime);

	mAnimation = mRoot->CreateAnimation2D<CAnimation2D>();
	mAnimation->AddSequence("EX_Peashooter_Loop", 1.0f, 1.0f, true, false);
	mBody->SetCollisionProfile("Peashooter_EX");
	
	return TRUE;
}

BOOL CPeashooter_EX::Init(const char* FileName)
{
	CSceneObject::Init(FileName);

	return TRUE;
}

HRESULT CPeashooter_EX::PreUpdate(FLOAT DeltaTime)
{
	CSceneObject::PreUpdate(DeltaTime);

	return S_OK;
}

HRESULT CPeashooter_EX::Update(FLOAT DeltaTime)
{
	CSceneObject::Update(DeltaTime);

	// 스프라이트를 발사 각도에 맞춰 회전
	mRoot->SetWorldRotationZ(mAngle);

	// 방향 벡터로 이동
	mMovement->SetMove(mDirection);
	mMovement->SetMoveSpeed(mSpeed);

	return S_OK;
}

HRESULT CPeashooter_EX::PostUpdate(FLOAT DeltaTime)
{
	CSceneObject::PostUpdate(DeltaTime);

	return S_OK;
}

HRESULT CPeashooter_EX::Collision(FLOAT DeltaTime)
{
	CSceneObject::Collision(DeltaTime);

	return S_OK;
}

HRESULT CPeashooter_EX::PreRender(FLOAT DeltaTime)
{
	CSceneObject::PreRender(DeltaTime);

	return S_OK;
}

HRESULT CPeashooter_EX::Render(FLOAT DeltaTime)
{
	CSceneObject::Render(DeltaTime);

	return S_OK;
}

HRESULT CPeashooter_EX::PostRender(FLOAT DeltaTime)
{
	CSceneObject::PostRender(DeltaTime);

	return S_OK;
}

CPeashooter_EX* CPeashooter_EX::Clone()
{
	return new CPeashooter_EX(*this);
}

void CPeashooter_EX::EndFrame(FLOAT DeltaTime)
{
	CSceneObject::EndFrame(DeltaTime);

}

HRESULT CPeashooter_EX::SceneDebugRender(FLOAT DeltaTime)
{
	CSceneObject::SceneDebugRender(DeltaTime);

	return S_OK;
}

//(스프라이트도 함께 회전)
// 각도로 방향 설정 
void CPeashooter_EX::SetBulletDirection(float angleInDegrees)
{
	mAngle = angleInDegrees;
	float rad = angleInDegrees * (XM_PI / 180.0f);
	mDirection.x = cosf(rad);
	mDirection.y = sinf(rad);
	mDirection.z = 0.0f;
}

// 벡터로 직접 방향 설정
void CPeashooter_EX::SetBulletDirection(const FVector3D& dir)
{
	mDirection = dir;
	mDirection.Normalize();
}

void CPeashooter_EX::SetBasicBulletCollisionProfile(const std::string& Name)
{
	
}

void CPeashooter_EX::CollisionCPeashooter_EX_Begin(const FVector3D& HitPoint, CColliderBase* Dest)
{
	CPeashooter_EX::CreatePeashot_EX_DeathEffect(HitPoint);
	this->Destroy();

	//printf_s("Peashooter과 충돌한 채널이름 : %s \n", Dest->GetProfile()->mName.c_str());	
}

void CPeashooter_EX::CollisionCPeashooter_EX_Overlap(const FVector3D& HitPoint, CColliderBase* Dest)
{

}

void CPeashooter_EX::CollisionCPeashooter_EX_End(class CColliderBase* Dest)
{
	
}

void CPeashooter_EX::CreatePeashot_EX_DeathEffect(const FVector3D& HitPoint)
{
	CPeashot_Ex_DeathEffect* Effect = m_Scene->CreateObj<CPeashot_Ex_DeathEffect>("PeashotDeath_EX_Effect");

	Effect->SetAnimation("PEASHOT_DEATH_EFFECT", 0.5f, 1.0f, false, false);
	Effect->SetWorldPos(HitPoint);
	Effect->SetWorldScale(256.0f, 256.0f);
}
