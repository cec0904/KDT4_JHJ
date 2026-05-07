#include "pch.h"
#include "CMoveDust.h"

USINGNAMESPACE(Engine)
USINGNAMESPACE(Client)

Client::CMoveDust::CMoveDust()
	:Client::CBaseEffect()
{

}

Client::CMoveDust::CMoveDust(const CMoveDust& _Effect)
	:Client::CBaseEffect(_Effect)
{

}

Client::CMoveDust::CMoveDust(CMoveDust&& _Effect)
	:Client::CBaseEffect(_Effect)
{

}

Client::CMoveDust::~CMoveDust()
{

}

BOOL Client::CMoveDust::Init()
{
	CSceneObject::Init();

	mRenderPtr = CreateComponent<Engine::CSpriteComponent>();
	mBody = CreateComponent<Engine::CColliderSphere2D>();

	mBody->SetRadius(30.0f);
	mBody->SetZOrder(Engine::Z_Order::Collider);

	mRenderPtr->SetTexture("DebugTex", TEXT("Texture\\Debug\\NSet.png"), 0);
	mRenderPtr->SetWorldScale(256.0f, 256.0f);
	mRenderPtr->SetZOrder(Engine::Z_Order::BackEffect);

	mRenderPtr->AddChild(mBody);
	mRenderPtr->SetPivot(0.5f, 0.3f);

	mAnimation = mRenderPtr->CreateAnimation2D<CAnimation2D>();
	mAnimation->AddSequence("PLAYER_MOVE_DUST_A", 0.5f, 1.0f, false, false);
	mAnimation->AddSequence("PLAYER_MOVE_DUST_B", 0.5f, 1.0f, false, false);
	mAnimation->AddSequence("PLAYER_MOVE_DUST_C", 0.5f, 1.0f, false, false);

	mAnimation->ChangeAnimation("PLAYER_MOVE_DUST_A");

	this->SetRootComponent(mRenderPtr);

	mBody->SetCollisionProfile("CollisionDebug");

	return TRUE;
}

HRESULT Client::CMoveDust::Update(FLOAT DeltaTime)
{
	CSceneObject::Update(DeltaTime);

	CMoveDust::DeathCheck();

	return S_OK;
}

HRESULT Client::CMoveDust::Render(FLOAT DeltaTime)
{
	CSceneObject::Render(DeltaTime);

	return S_OK;
}

void Client::CMoveDust::SetDustType(Move::Dust::Type _Type)
{
	switch (_Type)
	{
	case Move::Dust::Type::A:
	{
		mAnimation->ChangeAnimation("Dust_A");

		break;
	}
	case  Move::Dust::Type::B:
	{
		mAnimation->ChangeAnimation("Dust_B");

		break;
	}
	case Move::Dust::Type::C:
	{
		mAnimation->ChangeAnimation("Dust_C");

		break;
	}
	default:
		break;
	}
}

void CMoveDust::SetFlip(bool bFlip)
{
	if (mRenderPtr)
	{
		mRenderPtr->SetFlip(bFlip);
	}
}

void CMoveDust::DeathCheck()
{
	if (true == mAnimation->IsAnimationEnd())
	{
		this->Destroy();
	}
}
