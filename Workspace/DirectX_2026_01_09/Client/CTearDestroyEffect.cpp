#include "pch.h"
#include "CTearDestroyEffect.h"

USINGNAMESPACE(Engine)
USINGNAMESPACE(Client)

CTearDestroyEffect::CTearDestroyEffect()
	:CBaseEffect()
{

}

CTearDestroyEffect::CTearDestroyEffect(const CTearDestroyEffect& Obj)
	:CBaseEffect(Obj)
{

}

CTearDestroyEffect::CTearDestroyEffect(CTearDestroyEffect&& Obj)
	:CBaseEffect(Obj)
{

}

CTearDestroyEffect::~CTearDestroyEffect()
{
}

BOOL CTearDestroyEffect::Init()
{
	CBaseEffect::Init();

	mRenderPtr = CreateComponent<Engine::CSpriteComponent>();

	mRenderPtr->SetTexture("DebugTex", TEXT("Texture\\Debug\\NSet.png"), 0);
	mRenderPtr->SetWorldScale(75.f, 75.f);
	mRenderPtr->SetZOrder(Engine::FarmZorder::BOSS_CRY_EFFECT);

	mRenderPtr->SetPivot(0.5f, 0.3f);

	mAnimation = mRenderPtr->CreateAnimation2D<CAnimation2D>();
	mAnimation->AddSequence("ONION_ATTACK_DESTROY_EFFECT", 0.7f, 1.0f, false, false);

	mAnimation->ChangeAnimation("ONION_ATTACK_DESTROY_EFFECT");

	this->SetRootComponent(mRenderPtr);


	return TRUE;
}

HRESULT CTearDestroyEffect::Update(float DeltaTime)
{
	CBaseEffect::Update(DeltaTime);

	CTearDestroyEffect::DeathCheck();

	return S_OK;
}

void CTearDestroyEffect::SetStartPostion(const Engine::FVector3D& PlayerPos)
{
	this->SetRelativePos(PlayerPos);
}

void CTearDestroyEffect::SetFlip(bool bFlip)
{
	if (mRenderPtr)
	{
		mRenderPtr->SetFlip(bFlip);
	}
}

void CTearDestroyEffect::DeathCheck()
{
	if (true == mAnimation->IsAnimationEnd())
	{
		this->Destroy();
	}
}