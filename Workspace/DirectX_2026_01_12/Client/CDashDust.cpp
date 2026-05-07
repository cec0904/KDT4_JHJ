#include "pch.h"
#include "CDashDust.h"

USINGNAMESPACE(Engine)
USINGNAMESPACE(Client)

CDashDust::CDashDust()
	:CBaseEffect()
{
	
}

CDashDust::CDashDust(const CDashDust& Obj)
	:CBaseEffect(Obj)
{

}

CDashDust::CDashDust(CDashDust&& Obj)
	:CBaseEffect(Obj)
{

}

CDashDust::~CDashDust()
{

}

BOOL CDashDust::Init()
{
	CBaseEffect::Init();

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
	mAnimation->AddSequence("DASH_DUST_EFFECT", 0.8f, 1.0f, false, false);

	mAnimation->ChangeAnimation("DASH_DUST_EFFECT");

	this->SetRootComponent(mRenderPtr);

	mBody->SetCollisionProfile("CollisionDebug");

	return TRUE;
}

HRESULT CDashDust::Update(float DeltaTime)
{
	CBaseEffect::Update(DeltaTime);
	this->CDashDust::DeathCheck();

	return S_OK;
}

void CDashDust::SetFlip(bool bFlip)
{
	if (mRenderPtr)
	{
		mRenderPtr->SetFlip(bFlip);
	}
}

void CDashDust::DeathCheck()
{
	if (true == mAnimation->IsAnimationEnd())
	{
		this->Destroy();
	}
}

void CDashDust::SetStartPostion(const Engine::FVector3D& PlayerPos)
{
	this->SetRelativePos(PlayerPos);
}
