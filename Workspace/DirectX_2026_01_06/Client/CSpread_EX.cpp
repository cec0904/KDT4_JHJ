#include "pch.h"
#include <Engine/CScene.h>


#include "CSpread_Ex_DeathEffect.h"
#include "CSpread_EX.h"

USINGNAMESPACE(Engine)
USINGNAMESPACE(Client)

CSpread_EX::CSpread_EX()
	: CSceneObject()
{

}

CSpread_EX::CSpread_EX(const CSpread_EX& Prototype)
	: CSceneObject(Prototype)
	, mSpeed(Prototype.mSpeed)
	, mDirection(Prototype.mDirection)
	, mAngle(Prototype.mAngle)
	, mfWidth(Prototype.mfWidth)
	, mfHeight(Prototype.mfHeight)
	, mfLifeTime(Prototype.mLifeTime)
{

}

CSpread_EX::CSpread_EX(CSpread_EX&& Prototype) noexcept
	: CSceneObject(Prototype)
	, mSpeed(Prototype.mSpeed)
	, mDirection(Prototype.mDirection)
	, mAngle(Prototype.mAngle)
	, mfWidth(Prototype.mfWidth)
	, mfHeight(Prototype.mfHeight)
	, mfLifeTime(Prototype.mLifeTime)
{

}

CSpread_EX::~CSpread_EX()
{

}

// SceneComponent 컴포넌트 하나 만들어서 mSub 하나 만들어야겠다..
BOOL CSpread_EX::Init()
{
	CSceneObject::Init();

	mRoot = CreateComponent<Engine::CSpriteComponent>();
	mFlame = CreateComponent<Engine::CSpriteComponent>();
	mBody = CreateComponent<Engine::CColliderSphere2D>();
	mMovement = CreateComponent<Engine::CMovementComponent>();

	mRoot->SetTexture("Wallnut", TEXT("Texture/Wallnut.png"), 0);
	mRoot->SetTint(1.0f, 1.0f, 1.0f);
	mRoot->SetOpacity(1.0f);
	mRoot->SetWorldScale(mfWidth, mfHeight, 1.f);
	mRoot->SetPivot(+0.5f, +0.5f);
	mRoot->SetZOrder(Engine::Z_Order::CPeashooter_EX);

	SetRootComponent(mRoot);

	mRoot->AddChild(mFlame);

	//Flame 추가
	mFlame->SetRelativePos({ -50.0f, 0.0f, 0.0f });
	mFlame->SetWorldScale({ mfWidth, mfHeight });
	mFlame->SetPivot({ 0.5f, 0.5f });

	mFlame->SetZOrder((Engine::Z_Order::CPeashooter_EX - 1));


	mSubAnimation = mFlame->CreateAnimation2D<Engine::CAnimation2D>();
	mSubAnimation->AddSequence("Spread_EX_Flame", 0.3f, 1.0f, true, true);
	mSubAnimation->ChangeAnimation("Spread_EX_Flame");

	mRoot->AddChild(mBody);
	mBody->SetRadius(20.0f);
	mBody->SetCollisionBeginFunc<CSpread_EX>(this, &CSpread_EX::CollisionCSpread_EX_Begin);
	mBody->SetCollisionOverlapFunc<CSpread_EX>(this, &CSpread_EX::CollisionCSpread_EX_Overlap);
	mBody->SetCollisionEndFunc<CSpread_EX>(this, &CSpread_EX::CollisionCSpread_EX_End);
	mBody->SetZOrder(Engine::Z_Order::Collider);
	mBody->SetRelativePos({ 10.0f, 0.0f });

	mMovement->SetUpdateComponent(mRoot);
	mMovement->SetMoveSpeed(mSpeed);
	mMovement->SetVelocityInit(false);
	this->SetLifeTime(mfLifeTime);

	mAnimation = mRoot->CreateAnimation2D<CAnimation2D>();
	mAnimation->AddSequence("Spread_EX_Spawn", 0.4f, 1.0f, false, false);
	mAnimation->AddSequence("Spread_EX_Loop", 0.5f, 1.0f, true, false);

	mAnimation->ChangeAnimation("Spread_EX_Spawn");


	mAnimation->SetEndFunction<CSpread_EX>("Spread_EX_Spawn", this, &CSpread_EX::Spread_Ex_Spawn_Animation_End);

	mFlame->SetEnable(false);

	mBody->SetCollisionProfile("Spread_EX");

	return TRUE;
}

BOOL CSpread_EX::Init(const char* FileName)
{
	CSceneObject::Init(FileName);

	return TRUE;
}

HRESULT CSpread_EX::PreUpdate(FLOAT DeltaTime)
{
	CSceneObject::PreUpdate(DeltaTime);

	return S_OK;
}

HRESULT CSpread_EX::Update(FLOAT DeltaTime)
{
	CSceneObject::Update(DeltaTime);

	// 스프라이트를 발사 각도에 맞춰 회전
	mRoot->SetWorldRotationZ(mAngle);

	// 방향 벡터로 이동
	mMovement->SetMove(mDirection);
	mMovement->SetMoveSpeed(mSpeed);
	
	return S_OK;
}

HRESULT CSpread_EX::PostUpdate(FLOAT DeltaTime)
{
	CSceneObject::PostUpdate(DeltaTime);

	return S_OK;
}

HRESULT CSpread_EX::Collision(FLOAT DeltaTime)
{
	CSceneObject::Collision(DeltaTime);

	return S_OK;
}

HRESULT CSpread_EX::PreRender(FLOAT DeltaTime)
{
	CSceneObject::PreRender(DeltaTime);

	return S_OK;
}

HRESULT CSpread_EX::Render(FLOAT DeltaTime)
{
	CSceneObject::Render(DeltaTime);

	return S_OK;
}

HRESULT CSpread_EX::PostRender(FLOAT DeltaTime)
{
	CSceneObject::PostRender(DeltaTime);

	return S_OK;
}

CSpread_EX* CSpread_EX::Clone()
{
	return new CSpread_EX(*this);
}

void CSpread_EX::EndFrame(FLOAT DeltaTime)
{
	CSceneObject::EndFrame(DeltaTime);

}

HRESULT CSpread_EX::SceneDebugRender(FLOAT DeltaTime)
{
	CSceneObject::SceneDebugRender(DeltaTime);

	return S_OK;
}

//(스프라이트도 함께 회전)
// 각도로 방향 설정 
void CSpread_EX::SetBulletDirection(float angleInDegrees)
{
	mAngle = angleInDegrees;
	float rad = angleInDegrees * (XM_PI / 180.0f);
	mDirection.x = cosf(rad);
	mDirection.y = sinf(rad);
	mDirection.z = 0.0f;
}

// 벡터로 직접 방향 설정
void CSpread_EX::SetBulletDirection(const FVector3D& dir)
{
	mDirection = dir;
	mDirection.Normalize();
}

void CSpread_EX::SetBasicBulletCollisionProfile(const std::string& Name)
{

}

void CSpread_EX::CollisionCSpread_EX_Begin(const FVector3D& HitPoint, CColliderBase* Dest)
{
	CSpread_EX::CreateSpread_EX_DeathEffect(HitPoint);
	this->Destroy();

	printf_s("CSpread_EX과 충돌한 채널이름 : %s \n", Dest->GetProfile()->mName.c_str());	
}

void CSpread_EX::CollisionCSpread_EX_Overlap(const FVector3D& HitPoint, CColliderBase* Dest)
{

}

void CSpread_EX::CollisionCSpread_EX_End(class CColliderBase* Dest)
{

}

void CSpread_EX::CreateSpread_EX_DeathEffect(const FVector3D& HitPoint)
{
	CSpread_Ex_DeathEffect* Effect = m_Scene->CreateObj<CSpread_Ex_DeathEffect>("Spread_EX_Death");

	Effect->SetAnimation("Spread_EX_Death", 0.3f, 1.0f, false, false);
	Effect->SetWorldPos(HitPoint);
	Effect->SetWorldScale(756.0f, 756.0f);
}

void CSpread_EX::Spread_Ex_Spawn_Animation_End()
{
	mAnimation->ChangeAnimation("Spread_EX_Loop");
	mFlame->SetEnable(true);
}


