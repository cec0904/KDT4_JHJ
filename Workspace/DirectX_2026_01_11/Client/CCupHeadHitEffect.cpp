#include "pch.h"
#include "CCupHeadHitEffect.h"

USINGNAMESPACE(Engine)
USINGNAMESPACE(Client)

CCupHeadHitEffect::CCupHeadHitEffect()
	:CBaseEffect()
{

}

CCupHeadHitEffect::CCupHeadHitEffect(const CCupHeadHitEffect& Obj)
	:CBaseEffect(Obj)
{

}

CCupHeadHitEffect::CCupHeadHitEffect(CCupHeadHitEffect&& Obj)
	:CBaseEffect(Obj)
{

}

CCupHeadHitEffect::~CCupHeadHitEffect()
{

}


BOOL CCupHeadHitEffect::Init()
{
	CBaseEffect::Init();

	mRenderPtr = CreateComponent<Engine::CSpriteComponent>();
	mBody = CreateComponent<Engine::CColliderSphere2D>();

	mBody->SetRadius(30.0f);
	mBody->SetZOrder(Engine::Z_Order::Collider);

	mRenderPtr->SetTexture("DebugTex", TEXT("Texture\\Debug\\NSet.png"), 0);
	mRenderPtr->SetWorldScale(256.0f, 256.0f);
	mRenderPtr->SetZOrder(Engine::Z_Order::Effect);

	mRenderPtr->AddChild(mBody);
	mRenderPtr->SetPivot(0.5f, 0.5f);

	mAnimation = mRenderPtr->CreateAnimation2D<CAnimation2D>();
	mAnimation->AddSequence("PLAYER_HIT_EFFECT", 0.5f, 1.0f, false, false);

	mAnimation->ChangeAnimation("PLAYER_HIT_EFFECT");

	this->SetRootComponent(mRenderPtr);

	mBody->SetCollisionProfile("CollisionDebug");

	return TRUE;
}

HRESULT CCupHeadHitEffect::Update(float DeltaTime)
{
	CBaseEffect::Update(DeltaTime);
	this->CCupHeadHitEffect::DeathCheck();

	return S_OK;
}

void CCupHeadHitEffect::SetFlip(bool bFlip)
{
	if (mRenderPtr)
	{
		mRenderPtr->SetFlip(bFlip);
	}
}

void CCupHeadHitEffect::DeathCheck()
{
	if (true == mAnimation->IsAnimationEnd())
	{
		this->Destroy();
	}
}

void CCupHeadHitEffect::SetStartPostion(const Engine::FVector3D& PlayerPos)
{
	this->SetRelativePos(PlayerPos);
}
