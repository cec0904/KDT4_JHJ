#include "pch.h"
#include <Engine/CScene.h>
#include "CPotato_Attck_Parry_Effect.h"

#include "CCupHead.h"

#include "CBasePotatoBossParryBall.h"

USINGNAMESPACE(Engine)
USINGNAMESPACE(Client)

CBasePotatoBossParryBall::CBasePotatoBossParryBall()
	: CSceneObject()
{

}

CBasePotatoBossParryBall::CBasePotatoBossParryBall(const CBasePotatoBossParryBall& Prototype)
	: CSceneObject(Prototype)
{

}

CBasePotatoBossParryBall::CBasePotatoBossParryBall(CBasePotatoBossParryBall&& Prototype) noexcept
	: CSceneObject(Prototype)
{

}

CBasePotatoBossParryBall::~CBasePotatoBossParryBall()
{

}


BOOL Client::CBasePotatoBossParryBall::Init()
{
	CSceneObject::Init();

	mSprite = CreateComponent<Engine::CSpriteComponent>();

	mSprite->SetTexture("Tex_potato_attack_ball", TEXT("Texture\\Level\\BossFarmLevel\\potato_attack_snake.png"));
	mSprite->SetPivot({ 0.5f, 0.5f });
	mSprite->SetTint(1.0f, 1.0f, 1.0f);
	mSprite->SetWorldScale({ 133.f, 139.f });
	mSprite->SetZOrder(Engine::FarmZorder::BOSS_BULLET);

	mAnimation = mSprite->CreateAnimation2D<CAnimation2D>();

	mAnimation->AddSequence("POTAO_ATTACK_PARRY_BALL", 1.0f, 1.0f, true, false);
	mAnimation->ChangeAnimation("POTAO_ATTACK_PARRY_BALL");

	SetRootComponent(mSprite);

	mColliderBody = CreateComponent<Engine::CColliderSphere2D>();

	mColliderBody->SetRadius(50.0f);

	mSprite->AddChild(mColliderBody);
	mColliderBody->SetZOrder(Engine::FarmZorder::COLLIDER);
	mColliderBody->SetCollisionProfile("PotatoBossParryBall");

	mColliderBody->SetCollisionBeginFunc<CBasePotatoBossParryBall>(this, &CBasePotatoBossParryBall::OnCollisionBegin);
	mColliderBody->SetCollisionOverlapFunc<CBasePotatoBossParryBall>(this, &CBasePotatoBossParryBall::OnCollisionOverlap);
	mColliderBody->SetCollisionEndFunc<CBasePotatoBossParryBall>(this, &CBasePotatoBossParryBall::OnCollisionEnd);

	mMovement = CreateComponent<Engine::CMovementComponent>();
	mMovement->SetUpdateComponent(mSprite);
	mDirection = mSprite->GetAxis(EAxis::X) * -1.0f;
	mMovement->SetMove(mDirection);          // 원하는 벡터 직접 지정
	mMovement->SetVelocityInit(false); // 프레임마다 0으로 초기화 안 하도록
	mMovement->SetMoveSpeed(mSpeed);   // mSpeed는 800.f 같은 값으로 조절


	return TRUE;
}

BOOL Client::CBasePotatoBossParryBall::Init(const char* FileName)
{
	CSceneObject::Init(FileName);

	return TRUE;
}

HRESULT Client::CBasePotatoBossParryBall::PreUpdate(FLOAT DeltaTime)
{
	CSceneObject::PreUpdate(DeltaTime);

	return S_OK;
}

HRESULT Client::CBasePotatoBossParryBall::Update(FLOAT DeltaTime)
{
	CSceneObject::Update(DeltaTime);

	mMovement->SetMove(mRootComponent->GetAxis(EAxis::X) * -1.0f);

	return S_OK;
}

HRESULT Client::CBasePotatoBossParryBall::PostUpdate(FLOAT DeltaTime)
{
	CSceneObject::PostUpdate(DeltaTime);

	return S_OK;
}

HRESULT Client::CBasePotatoBossParryBall::Collision(FLOAT DeltaTime)
{
	CSceneObject::Collision(DeltaTime);

	return S_OK;
}

HRESULT Client::CBasePotatoBossParryBall::PreRender(FLOAT DeltaTime)
{
	CSceneObject::PreRender(DeltaTime);

	return S_OK;
}

HRESULT Client::CBasePotatoBossParryBall::Render(FLOAT DeltaTime)
{
	CSceneObject::Render(DeltaTime);

	return S_OK;
}

HRESULT Client::CBasePotatoBossParryBall::PostRender(FLOAT DeltaTime)
{
	CSceneObject::PostRender(DeltaTime);

	return S_OK;
}

Client::CBasePotatoBossParryBall* Client::CBasePotatoBossParryBall::Clone()
{
	return new CBasePotatoBossParryBall(*this);
}

void CBasePotatoBossParryBall::OnCollisionBegin(const Engine::FVector3D& HitPoint, Engine::CColliderBase* Dest)
{
	
}

void CBasePotatoBossParryBall::OnCollisionOverlap(const Engine::FVector3D& HitPoint, Engine::CColliderBase* Dest)
{
	if (Dest->GetProfile()->mChannel == ECollisionChannel::Player)
	{
		CCupHead* pDynamicPtr = dynamic_cast<CCupHead*>(Dest->GetOwner());

		if (pDynamicPtr)
		{
			if (pDynamicPtr->GetIsParry())
			{
				CBasePotatoBossParryBall::CreateSnakeParryDestroy(HitPoint);
				this->Destroy();
			}
		}
	}
}

void CBasePotatoBossParryBall::OnCollisionEnd(Engine::CColliderBase* Dest)
{

}

void CBasePotatoBossParryBall::CreateSnakeParryDestroy(const Engine::FVector3D& HitPoint)
{
	// 이펙트 생성
	CPotato_Attck_Parry_Effect* CPotatoAttckParryEffect = m_Scene->CreateObj<CPotato_Attck_Parry_Effect>("otato_Attck_Parry_Effect");
	CPotatoAttckParryEffect->SetZOrder(Engine::Z_Order::Effect);

	CPotatoAttckParryEffect->SetWorldPos(mSprite->GetWorldPosition());
	CPotatoAttckParryEffect->SetWorldScale(200.0f, 200.f);
}
