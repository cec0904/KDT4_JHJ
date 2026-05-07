#include "pch.h"
#include <Engine/CScene.h>
#include "CDragonPeashotProjectile.h"

USINGNAMESPACE(Engine)
USINGNAMESPACE(Client)

CDragonPeashotProjectile::CDragonPeashotProjectile()
	: CSceneObject()
{
}

CDragonPeashotProjectile::CDragonPeashotProjectile(const CDragonPeashotProjectile& Prototype)
	: CSceneObject(Prototype)
{
}

CDragonPeashotProjectile::CDragonPeashotProjectile(CDragonPeashotProjectile&& Prototype) noexcept
	: CSceneObject(Prototype)
{
}

CDragonPeashotProjectile::~CDragonPeashotProjectile()
{
}

BOOL CDragonPeashotProjectile::Init()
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
	mCollider->SetBoxSize({ 20.f, 50.f }); // 충돌체 크기 조정 필요
	mCollider->SetZOrder(Engine::DragonZorder::Debug);

	// 충돌 함수 바인딩
	mCollider->SetCollisionBeginFunc<CDragonPeashotProjectile>(this, &CDragonPeashotProjectile::OnCollisionBegin);

	mRenderer->AddChild(mCollider);
	mRenderer->SetTexture("Tex_GreenBox", TEXT("Texture\\DebugImage\\GreenBox.png"));
	mRenderer->SetAutoSize();

	mMovement = CreateComponent<CMovementComponent>();
	mMovement->SetUpdateComponent(mRoot);
	mMovement->SetMoveSpeed(mSpeed);
	mMovement->SetVelocityInit(false);

	// 애니메이션 설정
	mAnimation = mRenderer->CreateAnimation2D<CAnimation2D>();

	// [중요] "Dragon_Peashot_Projectile" 애니메이션을 CAnimation2DManager에 등록해야 합니다.
	// 등록되어 있다면 아래 주석을 해제하세요.
	mAnimation->AddSequence("GreenRing", 1.0f, 1.0f, true, false);
	mAnimation->ChangeAnimation("GreenRing");

	// 임시 텍스처 (애니메이션 없을 시 확인용)

	// 5초 후 자동 삭제
	SetLifeTime(5.0f);

	// 충돌 프로필 설정 (플레이어 공격용)
	mCollider->SetCollisionProfile("DragonBeam");

	return TRUE;
}

HRESULT CDragonPeashotProjectile::PreUpdate(FLOAT DeltaTime)
{
	CSceneObject::PreUpdate(DeltaTime);
	return S_OK;
}

HRESULT CDragonPeashotProjectile::Update(FLOAT DeltaTime)
{
	CSceneObject::Update(DeltaTime);

	// 방향으로 이동
	mMovement->SetMove(mDirection);
	mMovement->SetMoveSpeed(mSpeed);

	return S_OK;
}

CDragonPeashotProjectile* CDragonPeashotProjectile::Clone()
{
	return new CDragonPeashotProjectile(*this);
}

void CDragonPeashotProjectile::SetSpeed(float Speed)
{
	mSpeed = Speed;
}

void CDragonPeashotProjectile::SetDirection(const Engine::FVector3D& Dir)
{
	mDirection = Dir;
	mDirection.Normalize();

	// ✅ 방향에 맞춰 회전 (Z축 회전)
	// atan2(y, x)는 라디안 값을 반환하므로 Degree로 변환
	float angleRad = std::atan2(mDirection.y, mDirection.x);
	float angleDeg = angleRad * (180.0f / XM_PI);

	// 스프라이트 회전 적용
	if (mRenderer)
	{
		mRenderer->SetRelativeRotationZ(angleDeg);
	}
}

void CDragonPeashotProjectile::OnCollisionBegin(const Engine::FVector3D& HitPoint, Engine::CColliderBase* Dest)
{
	// 플레이어와 충돌 시 처리 로직
	// 예: 이펙트 생성 후 Destroy()
}

void CDragonPeashotProjectile::SetSharedHitFlag(std::shared_ptr<bool> Flag)
{
	mSharedHitFlag = Flag;
}

bool CDragonPeashotProjectile::TryApplyDamage()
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