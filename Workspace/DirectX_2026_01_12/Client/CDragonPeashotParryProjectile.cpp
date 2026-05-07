#include "pch.h"
#include <Engine/CScene.h>

#include "CCupHead.h"
#include "CDragonPeashotParryProjectile.h"

USINGNAMESPACE(Engine)
USINGNAMESPACE(Client)

CDragonPeashotParryProjectile::CDragonPeashotParryProjectile()
	: CSceneObject()
{
}

CDragonPeashotParryProjectile::CDragonPeashotParryProjectile(const CDragonPeashotParryProjectile& Prototype)
	: CSceneObject(Prototype)
{
}

CDragonPeashotParryProjectile::CDragonPeashotParryProjectile(CDragonPeashotParryProjectile&& Prototype) noexcept
	: CSceneObject(Prototype)
{
}

CDragonPeashotParryProjectile::~CDragonPeashotParryProjectile()
{
}

BOOL CDragonPeashotParryProjectile::Init()
{
	CSceneObject::Init();

	mRoot = CreateComponent<CSceneComponent>();
	SetRootComponent(mRoot);

	// ZOrder 설정 (Meteo와 동일한 레이어 사용)
	mRoot->SetZOrder(Engine::DragonZorder::Meteo);

	mRenderer = CreateComponent<CSpriteComponent>();
	mRenderer->SetPivot(0.5f, 0.5f);
	mRenderer->SetZOrder(Engine::DragonZorder::Meteo);
	mRoot->AddChild(mRenderer);

	mCollider = CreateComponent<CColliderOBB2D>();
	mCollider->SetBoxSize({ 50.f, 80.f }); // 충돌체 크기 조정 필요
	mCollider->SetZOrder(Engine::DragonZorder::Debug);

	// 충돌 함수 바인딩
	mCollider->SetCollisionBeginFunc<CDragonPeashotParryProjectile>(this, &CDragonPeashotParryProjectile::OnCollisionBegin);

	mRenderer->AddChild(mCollider);
	mRenderer->SetTexture("Tex_GreenBox", TEXT("Texture\\DebugImage\\GreenBox.png"));
	mRenderer->SetAutoSize();

	mMovement = CreateComponent<CMovementComponent>();
	mMovement->SetUpdateComponent(mRoot);
	mMovement->SetMoveSpeed(mSpeed);
	mMovement->SetVelocityInit(false);

	// 애니메이션 설정
	mAnimation = mRenderer->CreateAnimation2D<CAnimation2D>();

	// [중요] 패리 가능한 분홍색 애니메이션 등록 (이름 확인 필요)
	// 예: "PinkRing"
	mAnimation->AddSequence("PinkRing", 1.0f, 1.0f, true, false);
	mAnimation->ChangeAnimation("PinkRing");

	// 5초 후 자동 삭제
	SetLifeTime(5.0f);

	// [중요] 패리 가능한 충돌 프로필 설정
	// 기존 "MonsterAttack" 대신 패리 가능한 채널/프로필을 사용해야 합니다.
	// 예: "MonsterAttackParry" 혹은 "ParryObject" (프로젝트 설정에 맞게 변경하세요)
	mCollider->SetCollisionProfile("DragonParryBeam");

	mCollider->SetCollisionBeginFunc<CDragonPeashotParryProjectile>(this, &CDragonPeashotParryProjectile::OnCollisionBegin);
	mCollider->SetCollisionOverlapFunc<CDragonPeashotParryProjectile>(this, &CDragonPeashotParryProjectile::OnCollisionOverlap);
	mCollider->SetCollisionEndFunc<CDragonPeashotParryProjectile>(this, &CDragonPeashotParryProjectile::OnCollisionEnd);

	return TRUE;
}

HRESULT CDragonPeashotParryProjectile::PreUpdate(FLOAT DeltaTime)
{
	CSceneObject::PreUpdate(DeltaTime);
	return S_OK;
}

HRESULT CDragonPeashotParryProjectile::Update(FLOAT DeltaTime)
{
	CSceneObject::Update(DeltaTime);

	// 방향으로 이동
	mMovement->SetMove(mDirection);
	mMovement->SetMoveSpeed(mSpeed);

	return S_OK;
}

CDragonPeashotParryProjectile* CDragonPeashotParryProjectile::Clone()
{
	return new CDragonPeashotParryProjectile(*this);
}

void CDragonPeashotParryProjectile::SetSpeed(float Speed)
{
	mSpeed = Speed;
}

void CDragonPeashotParryProjectile::SetDirection(const Engine::FVector3D& Dir)
{
	mDirection = Dir;
	mDirection.Normalize();

	// ✅ 방향에 맞춰 회전 (Z축 회전)
	float angleRad = std::atan2(mDirection.y, mDirection.x);
	float angleDeg = angleRad * (180.0f / XM_PI);

	// 스프라이트 회전 적용
	if (mRenderer)
	{
		mRenderer->SetRelativeRotationZ(angleDeg);
	}
}

void CDragonPeashotParryProjectile::OnCollisionBegin(const Engine::FVector3D& HitPoint, Engine::CColliderBase* Dest)
{
	// 플레이어와 충돌 시 처리 로직
	// 패리 성공 여부는 보통 플레이어 쪽에서 처리하거나, 여기서 Dest가 플레이어인지 확인 후 처리
}

void CDragonPeashotParryProjectile::OnCollisionOverlap(const Engine::FVector3D& HitPoint, Engine::CColliderBase* Dest)
{
	if (Dest->GetProfile()->mChannel == ECollisionChannel::Player)
	{
		CCupHead* pDynamicPtr = dynamic_cast<CCupHead*>(Dest->GetOwner());

		if (pDynamicPtr)
		{
			if (pDynamicPtr->GetIsParry())
			{
				this->Destroy();
			}
		}
	}
}

void CDragonPeashotParryProjectile::OnCollisionEnd(Engine::CColliderBase* Dest)
{
	
}