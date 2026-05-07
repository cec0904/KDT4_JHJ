#include "pch.h"
#include <Engine/CSpriteComponent.h>
#include <Engine/CAnimation2D.h>
#include <Engine/CAudioComponent.h>

#include "CCharge_Up_EX.h"

USINGNAMESPACE(Engine)
USINGNAMESPACE(Client)

CCharge_Up_EX::CCharge_Up_EX()
	: CBaseEffect()

{
}

CCharge_Up_EX::CCharge_Up_EX(const CCharge_Up_EX& Obj)
	: CBaseEffect(Obj)
{
}

CCharge_Up_EX::CCharge_Up_EX(CCharge_Up_EX&& Obj)
	: CBaseEffect(Obj)
{
}

CCharge_Up_EX::~CCharge_Up_EX()
{
}

BOOL CCharge_Up_EX::Init()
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
	mAnimation->AddSequence("ex_charge_up", 0.5f, 1.0f, false, false);

	mAnimation->ChangeAnimation("ex_charge_up");

	this->SetRootComponent(mRenderPtr);

	mBody->SetCollisionProfile("CollisionDebug");

	return TRUE;
}

HRESULT CCharge_Up_EX::Update(float DeltaTime)
{
	CBaseEffect::Update(DeltaTime);
	this->CCharge_Up_EX::DeathCheck();

	return S_OK;
}

void CCharge_Up_EX::SetFlip(bool bFlip)
{
	if (mRenderPtr)
	{
		mRenderPtr->SetFlip(bFlip);
	}
}

void CCharge_Up_EX::DeathCheck()
{
	if (true == mAnimation->IsAnimationEnd())
	{
		this->Destroy();
	}
}

void CCharge_Up_EX::SetStartPostion(const Engine::FVector3D& PlayerPos)
{
	this->SetRelativePos(PlayerPos);
}

