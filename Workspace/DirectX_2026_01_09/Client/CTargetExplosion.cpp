#include "pch.h"
#include "CTargetExplosion.h"

USINGNAMESPACE(Engine)
USINGNAMESPACE(Client)

CTargetExplosion::CTargetExplosion()
	:CBaseEffect()
{

}

CTargetExplosion::CTargetExplosion(const CTargetExplosion& Obj)
	:CBaseEffect(Obj)
{

}

CTargetExplosion::CTargetExplosion(CTargetExplosion&& Obj)
	:CBaseEffect(Obj)
{

}

CTargetExplosion::~CTargetExplosion()
{
}

BOOL CTargetExplosion::Init()
{
	CBaseEffect::Init();

	mRenderPtr = CreateComponent<Engine::CSpriteComponent>();

	mRenderPtr->SetTexture("DebugTex", TEXT("Texture\\Debug\\NSet.png"), 0);
	mRenderPtr->SetWorldScale(256.0f, 256.0f);
	mRenderPtr->SetZOrder(Engine::Z_Order::Effect);

	mRenderPtr->SetPivot(0.5f, 0.3f);

	mAnimation = mRenderPtr->CreateAnimation2D<CAnimation2D>();
	mAnimation->AddSequence("BOSS_EXPLOSION_EFFECT", 0.7f, 1.0f, false, false);

	mAnimation->ChangeAnimation("BOSS_EXPLOSION_EFFECT");

	this->SetRootComponent(mRenderPtr);


	return TRUE;
}

HRESULT CTargetExplosion::Update(float DeltaTime)
{
	CBaseEffect::Update(DeltaTime);

	CTargetExplosion::DeathCheck();

	return S_OK;
}

void CTargetExplosion::SetStartPostion(const Engine::FVector3D& PlayerPos)
{
	this->SetRelativePos(PlayerPos);
}

void CTargetExplosion::SetFlip(bool bFlip)
{
	if (mRenderPtr)
	{
		mRenderPtr->SetFlip(bFlip);
	}
}

void CTargetExplosion::DeathCheck()
{
	if (true == mAnimation->IsAnimationEnd())
	{
		this->Destroy();
	}
}