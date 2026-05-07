#include "pch.h"
#include <Engine/CScene.h>

#include "CTearDestroyEffect.h"
#include "COnionTearsProjectile.h"

USINGNAMESPACE(Engine)
USINGNAMESPACE(Client)

COnionTearsProjectile::COnionTearsProjectile()
	: CSceneObject()
{

}

COnionTearsProjectile::COnionTearsProjectile(const COnionTearsProjectile& Prototype)
	: CSceneObject(Prototype)
	, mSpeed(Prototype.mSpeed)
{

}

COnionTearsProjectile::COnionTearsProjectile(COnionTearsProjectile&& Prototype) noexcept
	: CSceneObject(Prototype)
	, mSpeed(Prototype.mSpeed)
{

}

COnionTearsProjectile::~COnionTearsProjectile()
{

}

BOOL COnionTearsProjectile::Init()
{
	CSceneObject::Init();

	mRoot = CreateComponent<CSceneComponent>();
	SetRootComponent(mRoot);

	mRoot->SetZOrder(Engine::FarmZorder::BOSS_BULLET);

	
	mRenderer = CreateComponent<CSpriteComponent>();
	mRenderer->SetPivot(0.5f, 0.5f);
	mRenderer->SetWorldScale({ 45.f, 76.f });
	mRenderer->SetZOrder(Engine::FarmZorder::BOSS_BULLET);
	mRoot->AddChild(mRenderer);

	
	mCollider = CreateComponent<CColliderOBB2D>();
	mCollider->SetBoxSize({ 10.f, 20.f }); 
	mCollider->SetCollisionProfile("COnionTearProjectile"); 
	mCollider->SetZOrder(Engine::FarmZorder::COLLIDER);

	mCollider->SetCollisionBeginFunc<COnionTearsProjectile>(this, &COnionTearsProjectile::OnCollisionBegin);
	mCollider->SetCollisionOverlapFunc<COnionTearsProjectile>(this, &COnionTearsProjectile::OnCollisionOverlap);
	mCollider->SetCollisionEndFunc<COnionTearsProjectile>(this, &COnionTearsProjectile::OnCollisionEnd);

	mRenderer->AddChild(mCollider);

	// 애니메이션 설정
	mAnimation = mRenderer->CreateAnimation2D<CAnimation2D>();

	// ONION_ATTACK 애니메이션 등록
	mAnimation->AddSequence("ONION_ATTACK", 0.5f, 1.0f, true, false);
	mAnimation->ChangeAnimation("ONION_ATTACK");

	return TRUE;
}

HRESULT COnionTearsProjectile::Update(FLOAT DeltaTime)
{
	CSceneObject::Update(DeltaTime);

	// 이동 로직
	FVector3D Pos = GetRelativePosition();
	Pos.y -= mSpeed * DeltaTime;
	this->SetRelativePos(Pos);

	return S_OK;
}

COnionTearsProjectile* COnionTearsProjectile::Clone()
{
	return new COnionTearsProjectile(*this);
}

void COnionTearsProjectile::OnCollisionBegin(const Engine::FVector3D& HitPoint, Engine::CColliderBase* Dest)
{
	if (Dest->GetProfile()->mChannel == ECollisionChannel::PixelCollision 
		|| Dest->GetProfile()->mChannel == ECollisionChannel::Player)
	{
		COnionTearsProjectile::CreateTearDestroy(HitPoint);
		this->Destroy();
	}
}

void COnionTearsProjectile::OnCollisionOverlap(const Engine::FVector3D& HitPoint, Engine::CColliderBase* Dest)
{

}

void COnionTearsProjectile::OnCollisionEnd(Engine::CColliderBase* Dest)
{

}

void COnionTearsProjectile::CreateTearDestroy(const Engine::FVector3D& HitPoint)
{
	// 이펙트 생성
	CTearDestroyEffect* pTearDestroyEffect = m_Scene->CreateObj<CTearDestroyEffect>("TearDestroyEffect");
	pTearDestroyEffect->SetZOrder(Engine::FarmZorder::BOSS_CRY_EFFECT);

	pTearDestroyEffect->SetWorldPos(HitPoint);
	pTearDestroyEffect->SetWorldScale(95.0f, 95.f);
}
