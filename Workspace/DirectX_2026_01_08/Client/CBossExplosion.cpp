#include "pch.h"
#include "CBossExplosion.h"

USINGNAMESPACE(Engine)
USINGNAMESPACE(Client)

CBossExplosion::CBossExplosion()
	:CBaseEffect()
{
}

CBossExplosion::CBossExplosion(const CBossExplosion& Obj)
	:CBaseEffect(Obj)
{
}

CBossExplosion::CBossExplosion(CBossExplosion&& Obj)
	:CBaseEffect(Obj)
{
}

CBossExplosion::~CBossExplosion()
{
}

BOOL CBossExplosion::Init()
{
	CBaseEffect::Init();

	mRenderPtr = CreateComponent<Engine::CSpriteComponent>();

	mRenderPtr->SetTexture("DebugTex", TEXT("Texture\\Debug\\NSet.png"), 0);
	mRenderPtr->SetWorldScale(256.0f, 256.0f);
	mRenderPtr->SetZOrder(Engine::Z_Order::Effect);

	mRenderPtr->SetPivot(0.5f, 0.3f);

	mAnimation = mRenderPtr->CreateAnimation2D<CAnimation2D>();
	mAnimation->AddSequence("BOSS_EXPLOSION_EFFECT", 0.5f, 1.0f, false, false);

	mAnimation->ChangeAnimation("BOSS_EXPLOSION_EFFECT");

	this->SetRootComponent(mRenderPtr);


	return TRUE;
}

HRESULT CBossExplosion::Update(float DeltaTime)
{
	CBaseEffect::Update(DeltaTime);

	CBossExplosion::DeathCheck();

	return S_OK;
}

void CBossExplosion::SetStartPostion(const Engine::FVector3D& PlayerPos)
{
	this->SetRelativePos(PlayerPos);
}

void CBossExplosion::SetFlip(bool bFlip)
{
	if (mRenderPtr)
	{
		mRenderPtr->SetFlip(bFlip);
	}
}

void CBossExplosion::DeathCheck()
{
	if (true == mAnimation->IsAnimationEnd())
	{
		this->Destroy();
	}
}
