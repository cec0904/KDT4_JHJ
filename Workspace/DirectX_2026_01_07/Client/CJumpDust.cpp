#include "pch.h"
#include "CJumpDust.h"

USINGNAMESPACE(Engine)
USINGNAMESPACE(Client)

CJumpDust::CJumpDust()
	:CBaseEffect()
{

}

CJumpDust::CJumpDust(const CJumpDust& Obj)
	:CBaseEffect(Obj)
{

}

CJumpDust::CJumpDust(CJumpDust&& Obj)
	:CBaseEffect(Obj)
{

}

CJumpDust::~CJumpDust()
{

}

BOOL CJumpDust::Init()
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
	mAnimation->AddSequence("JUMP_DUST_EFFECT", 0.4f, 1.0f, false, false);

	mAnimation->ChangeAnimation("JUMP_DUST_EFFECT");

	this->SetRootComponent(mRenderPtr);

	mBody->SetCollisionProfile("CollisionDebug");

	return TRUE;
}

HRESULT CJumpDust::Update(float DeltaTime)
{
	CBaseEffect::Update(DeltaTime);
	this->CJumpDust::DeathCheck();

	return S_OK;
}

void CJumpDust::SetFlip(bool bFlip)
{
	if (mRenderPtr)
	{
		mRenderPtr->SetFlip(bFlip);
	}
}

void CJumpDust::DeathCheck()
{
	if (true == mAnimation->IsAnimationEnd())
	{
		this->Destroy();
	}
}

void CJumpDust::SetStartPostion(const Engine::FVector3D& PlayerPos)
{
	this->SetRelativePos(PlayerPos);
}

