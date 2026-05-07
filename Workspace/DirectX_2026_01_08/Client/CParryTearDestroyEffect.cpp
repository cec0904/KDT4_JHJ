#include "pch.h"
#include "CParryTearDestroyEffect.h"

USINGNAMESPACE(Engine)
USINGNAMESPACE(Client)

CParryTearDestroyEffect::CParryTearDestroyEffect()
	:CBaseEffect()
{

}

CParryTearDestroyEffect::CParryTearDestroyEffect(const CParryTearDestroyEffect& Obj)
	:CBaseEffect(Obj)
{

}

CParryTearDestroyEffect::CParryTearDestroyEffect(CParryTearDestroyEffect&& Obj)
	:CBaseEffect(Obj)
{

}

CParryTearDestroyEffect::~CParryTearDestroyEffect()
{
}

BOOL CParryTearDestroyEffect::Init()
{
	CBaseEffect::Init();

	mRenderPtr = CreateComponent<Engine::CSpriteComponent>();

	mRenderPtr->SetTexture("DebugTex", TEXT("Texture\\Debug\\NSet.png"), 0);
	mRenderPtr->SetWorldScale(75.f, 75.f);
	mRenderPtr->SetZOrder(Engine::FarmZorder::BOSS_CRY_EFFECT);

	mRenderPtr->SetPivot(0.5f, 0.3f);

	mAnimation = mRenderPtr->CreateAnimation2D<CAnimation2D>();
	mAnimation->AddSequence("ONION_PARRY_ATTACK_DESTROY_EFFECT", 0.7f, 1.0f, false, false);

	mAnimation->ChangeAnimation("ONION_PARRY_ATTACK_DESTROY_EFFECT");

	this->SetRootComponent(mRenderPtr);


	return TRUE;
}

HRESULT CParryTearDestroyEffect::Update(float DeltaTime)
{
	CBaseEffect::Update(DeltaTime);

	CParryTearDestroyEffect::DeathCheck();

	return S_OK;
}

void CParryTearDestroyEffect::SetStartPostion(const Engine::FVector3D& PlayerPos)
{
	this->SetRelativePos(PlayerPos);
}

void CParryTearDestroyEffect::SetFlip(bool bFlip)
{
	if (mRenderPtr)
	{
		mRenderPtr->SetFlip(bFlip);
	}
}

void CParryTearDestroyEffect::DeathCheck()
{
	if (true == mAnimation->IsAnimationEnd())
	{
		this->Destroy();
	}
}