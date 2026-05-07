#include "pch.h"
#include <Engine/CScene.h>

#include "CCupHead.h"
#include "CParryTearDestroyEffect.h"
#include "COnionTearsParryProjectile.h"

USINGNAMESPACE(Engine)
USINGNAMESPACE(Client)

COnionTearsParryProjectile::COnionTearsParryProjectile()
	: CSceneObject()
{

}

COnionTearsParryProjectile::COnionTearsParryProjectile(const COnionTearsParryProjectile& Prototype)
	: CSceneObject(Prototype)
	, mSpeed(Prototype.mSpeed)
{

}

COnionTearsParryProjectile::COnionTearsParryProjectile(COnionTearsParryProjectile&& Prototype) noexcept
	: CSceneObject(Prototype)
	, mSpeed(Prototype.mSpeed)
{

}

COnionTearsParryProjectile::~COnionTearsParryProjectile()
{

}

BOOL COnionTearsParryProjectile::Init()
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
	mCollider->SetCollisionProfile("OnionAttackTearsParryProjectile");
	mCollider->SetZOrder(Engine::FarmZorder::COLLIDER);
	mCollider->SetCollisionBeginFunc<COnionTearsParryProjectile>(this, &COnionTearsParryProjectile::OnCollisionBegin);
	mCollider->SetCollisionOverlapFunc<COnionTearsParryProjectile>(this, &COnionTearsParryProjectile::OnCollisionOverlap);
	mCollider->SetCollisionEndFunc<COnionTearsParryProjectile>(this, &COnionTearsParryProjectile::OnCollisionEnd);

	mRenderer->AddChild(mCollider);

	// 애니메이션 설정
	mAnimation = mRenderer->CreateAnimation2D<CAnimation2D>();

	// ONION_ATTACK 애니메이션 등록
	mAnimation->AddSequence("ONION_PARRY_ATTACK", 0.5f, 1.0f, true, false);
	mAnimation->ChangeAnimation("ONION_PARRY_ATTACK");

	return TRUE;
}

HRESULT COnionTearsParryProjectile::Update(FLOAT DeltaTime)
{
	CSceneObject::Update(DeltaTime);

	// 이동 로직
	FVector3D Pos = GetRelativePosition();
	Pos.y -= mSpeed * DeltaTime;
	SetRelativePos(Pos);

	return S_OK;
}

COnionTearsParryProjectile* COnionTearsParryProjectile::Clone()
{
	return new COnionTearsParryProjectile(*this);
}

void COnionTearsParryProjectile::SetSpeed(float Speed)
{
	mSpeed = Speed;
}

void COnionTearsParryProjectile::OnCollisionBegin(const Engine::FVector3D& HitPoint, Engine::CColliderBase* Dest)
{
	if (Dest->GetProfile()->mChannel == ECollisionChannel::PixelCollision)
	{
		COnionTearsParryProjectile::CreateTearDestroyEffect(HitPoint);
		this->Destroy();
	}
}

void COnionTearsParryProjectile::OnCollisionOverlap(const Engine::FVector3D& HitPoint, Engine::CColliderBase* Dest)
{
	if (Dest->GetProfile()->mChannel == ECollisionChannel::Player)
	{
		CCupHead* pDynamicPtr = dynamic_cast<CCupHead*>(Dest->GetOwner());

		if (pDynamicPtr)
		{
			if (pDynamicPtr->GetIsParry())
			{
				COnionTearsParryProjectile::CreateTearDestroyEffect(HitPoint);
				this->Destroy();
			}
		}
	}
}

void COnionTearsParryProjectile::OnCollisionEnd(Engine::CColliderBase* Dest)
{

}

void COnionTearsParryProjectile::CreateTearDestroyEffect(const Engine::FVector3D& HitPoint)
{
	// 이펙트 생성
	CParryTearDestroyEffect* pTearDestroyEffect = m_Scene->CreateObj<CParryTearDestroyEffect>("ParryTearDestroyEffect");
	pTearDestroyEffect->SetZOrder(Engine::FarmZorder::BOSS_CRY_EFFECT);

	pTearDestroyEffect->SetWorldPos(HitPoint);
	pTearDestroyEffect->SetWorldScale(95.0f, 95.f);
}
