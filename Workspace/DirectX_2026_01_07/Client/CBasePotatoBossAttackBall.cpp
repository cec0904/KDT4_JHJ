#include "pch.h"
#include "CBasePotatoBossAttackBall.h"

USINGNAMESPACE(Engine)
USINGNAMESPACE(Client)

CBasePotatoBossAttackBall::CBasePotatoBossAttackBall()
	: CSceneObject()
{

}

CBasePotatoBossAttackBall::CBasePotatoBossAttackBall(const CBasePotatoBossAttackBall& Prototype)
	: CSceneObject(Prototype)
{

}

CBasePotatoBossAttackBall::CBasePotatoBossAttackBall(CBasePotatoBossAttackBall&& Prototype) noexcept
	: CSceneObject(Prototype)
{

}

CBasePotatoBossAttackBall::~CBasePotatoBossAttackBall()
{

}


BOOL Client::CBasePotatoBossAttackBall::Init()
{
	CSceneObject::Init();

	mSprite = CreateComponent<Engine::CSpriteComponent>();

	mSprite->SetTexture("Tex_potato_attack_ball", TEXT("Texture\\Level\\BossFarmLevel\\potato_attack_ball.png"));
	mSprite->SetPivot({ 0.5f, 0.5f });
	mSprite->SetTint(1.0f, 1.0f, 1.0f);
	mSprite->SetWorldScale({ 137.f, 140.f });
	mSprite->SetZOrder(Engine::FarmZorder::BOSS_BULLET);

	mAnimation = mSprite->CreateAnimation2D<CAnimation2D>();

	mAnimation->AddSequence("POTAO_ATTACK_BALL", 1.0f, 1.0f, true, false);
	mAnimation->ChangeAnimation("POTAO_ATTACK_BALL");

	SetRootComponent(mSprite);

	mColliderBody = CreateComponent<Engine::CColliderSphere2D>();

	mColliderBody->SetRadius(50.0f);

	mSprite->AddChild(mColliderBody);
	mColliderBody->SetZOrder(Engine::FarmZorder::COLLIDER);
	mColliderBody->SetCollisionProfile("PotatoBossAttackBall");

	mMovement = CreateComponent<Engine::CMovementComponent>();
	mMovement->SetUpdateComponent(mSprite);
	mDirection = mSprite->GetAxis(EAxis::X) * -1.0f;
	mMovement->SetMove(mDirection);          // 원하는 벡터 직접 지정
	mMovement->SetVelocityInit(false); // 프레임마다 0으로 초기화 안 하도록
	mMovement->SetMoveSpeed(mSpeed);   // mSpeed는 800.f 같은 값으로 조절
	this->SetLifeTime(mLifeTime);


	return TRUE;
}

BOOL Client::CBasePotatoBossAttackBall::Init(const char* FileName)
{
	CSceneObject::Init(FileName);

	return TRUE;
}

HRESULT Client::CBasePotatoBossAttackBall::PreUpdate(FLOAT DeltaTime)
{
	CSceneObject::PreUpdate(DeltaTime);

	return S_OK;
}

HRESULT Client::CBasePotatoBossAttackBall::Update(FLOAT DeltaTime)
{
	CSceneObject::Update(DeltaTime);

	mMovement->SetMove(mRootComponent->GetAxis(EAxis::X) * -1.0f);

	return S_OK;
}

HRESULT Client::CBasePotatoBossAttackBall::PostUpdate(FLOAT DeltaTime)
{
	CSceneObject::PostUpdate(DeltaTime);

	return S_OK;
}

HRESULT Client::CBasePotatoBossAttackBall::Collision(FLOAT DeltaTime)
{
	CSceneObject::Collision(DeltaTime);

	return S_OK;
}

HRESULT Client::CBasePotatoBossAttackBall::PreRender(FLOAT DeltaTime)
{
	CSceneObject::PreRender(DeltaTime);

	return S_OK;
}

HRESULT Client::CBasePotatoBossAttackBall::Render(FLOAT DeltaTime)
{
	CSceneObject::Render(DeltaTime);

	return S_OK;
}

HRESULT Client::CBasePotatoBossAttackBall::PostRender(FLOAT DeltaTime)
{
	CSceneObject::PostRender(DeltaTime);

	return S_OK;
}

Client::CBasePotatoBossAttackBall* Client::CBasePotatoBossAttackBall::Clone()
{
	return new CBasePotatoBossAttackBall(*this);
}
