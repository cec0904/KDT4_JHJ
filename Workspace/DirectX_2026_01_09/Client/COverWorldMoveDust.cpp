#include "pch.h"
#include "COverWorldMoveDust.h"

USINGNAMESPACE(Engine)
USINGNAMESPACE(Client)

COverWorldMoveDust::COverWorldMoveDust()
	:CBaseEffect()
{

}

COverWorldMoveDust::COverWorldMoveDust(const COverWorldMoveDust& Obj)
	:CBaseEffect(Obj)
{

}

COverWorldMoveDust::COverWorldMoveDust(COverWorldMoveDust&& Obj)
	:CBaseEffect(Obj)
{

}

COverWorldMoveDust::~COverWorldMoveDust()
{

}

BOOL COverWorldMoveDust::Init()
{
	CBaseEffect::Init();

	mRenderPtr = CreateComponent<Engine::CSpriteComponent>();
	mBody = CreateComponent<Engine::CColliderSphere2D>();

	mBody->SetRadius(30.0f);
	mBody->SetZOrder(Engine::Z_Order::Collider);

	mRenderPtr->SetTexture("Tex_BlueBox");
	mRenderPtr->SetWorldScale(75.0f, 75.0f);
	mRenderPtr->SetZOrder(Engine::Z_Order::BackEffect);

	mRenderPtr->AddChild(mBody);
	mRenderPtr->SetPivot(0.5f, 0.5f);

	mAnimation = mRenderPtr->CreateAnimation2D<CAnimation2D>();
	mAnimation->AddSequence("OVERWORLD_PLAYER_DUST", 0.8f, 1.0f, false, false);

	mAnimation->ChangeAnimation("OVERWORLD_PLAYER_DUST");

	this->SetRootComponent(mRenderPtr);

	mBody->SetCollisionProfile("CollisionDebug");

	return TRUE;
}

HRESULT COverWorldMoveDust::Update(float DeltaTime)
{
	CBaseEffect::Update(DeltaTime);
	this->COverWorldMoveDust::DeathCheck();

	return S_OK;
}

void COverWorldMoveDust::SetFlip(bool bFlip)
{
	if (mRenderPtr)
	{
		mRenderPtr->SetFlip(bFlip);
	}
}

void COverWorldMoveDust::DeathCheck()
{
	if (true == mAnimation->IsAnimationEnd())
	{
		this->Destroy();
	}
}

void COverWorldMoveDust::SetStartPostion(const Engine::FVector3D& PlayerPos)
{
	this->SetRelativePos(PlayerPos);
}
