#include "pch.h"
#include "CParryEffect.h"

USINGNAMESPACE(Engine)
USINGNAMESPACE(Client)

Client::CParryEffect::CParryEffect()
	:CBaseEffect()
{

}

Client::CParryEffect::CParryEffect(const CParryEffect& Obj)
	:CBaseEffect(Obj)
{

}

Client::CParryEffect::CParryEffect(CParryEffect&& Obj)
	:CBaseEffect(Obj)
{

}

Client::CParryEffect::~CParryEffect()
{

}

BOOL Client::CParryEffect::Init()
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
	mAnimation->AddSequence("PARRY_PINK_EFFECT", 0.4f, 1.0f, false, false);

	mAnimation->ChangeAnimation("PARRY_PINK_EFFECT");

	this->SetRootComponent(mRenderPtr);

	mBody->SetCollisionProfile("CollisionDebug");

	return TRUE;


}

HRESULT Client::CParryEffect::Update(float DeltaTime)
{
	CBaseEffect::Update(DeltaTime);

	this->CParryEffect::DeathCheck();

	return S_OK;
}

void Client::CParryEffect::SetFlip(bool bFlip)
{
	if (mRenderPtr)
	{
		mRenderPtr->SetFlip(bFlip);
	}
}

void Client::CParryEffect::SetStartPostion(const Engine::FVector3D& PlayerPos)
{
	this->SetRelativePos(PlayerPos);
}

void Client::CParryEffect::DeathCheck()
{
	if (true == mAnimation->IsAnimationEnd())
	{
		this->Destroy();
	}
}
