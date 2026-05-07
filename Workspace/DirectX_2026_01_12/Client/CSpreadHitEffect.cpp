#include "pch.h"
#include <Engine/CSpriteComponent.h>
#include <Engine/CAnimation2D.h>
#include <Engine/CAudioComponent.h>

#include "CSpreadHitEffect.h"

USINGNAMESPACE(Engine)
USINGNAMESPACE(Client)

CSpreadHitEffect::CSpreadHitEffect()
	: CBaseEffect()

{
}

CSpreadHitEffect::CSpreadHitEffect(const CSpreadHitEffect& Obj)
	: CBaseEffect(Obj)
{
}

CSpreadHitEffect::CSpreadHitEffect(CSpreadHitEffect&& Obj)
	: CBaseEffect(Obj)
{
}

CSpreadHitEffect::~CSpreadHitEffect()
{
}

BOOL CSpreadHitEffect::Init()
{
	CBaseEffect::Init();

	this->mRoot = CreateComponent<CSpriteComponent>();
	this->mRoot->SetPivot(0.5f, 0.5f);
	this->SetRootComponent(mRoot);

	this->mAnimation = this->mRoot->CreateAnimation2D<CAnimation2D>();

	this->mAudio = CreateComponent<CAudioComponent>();
	//오디오 추가해야함
	//this->mAudio->SetSound("Hit");
	this->mRoot->AddChild(mAudio);
	this->mRoot->SetZOrder(Engine::Z_Order::Effect);

	return TRUE;
}

HRESULT CSpreadHitEffect::Update(float DeltaTime)
{
	CBaseEffect::Update(DeltaTime);

	return S_OK;
}

void CSpreadHitEffect::AnimationEnd()
{
	if (mLoop == false)
	{
		Destroy();
	}
}

void CSpreadHitEffect::SetAnimation(const std::string& Name, float PlayTime, float PlayRate, bool Loop, bool Reverse)
{
	this->mLoop = Loop;

	this->mAnimation->AddSequence(Name, PlayTime, PlayRate, Loop, Reverse);
	this->mAnimation->SetEndFunction<CSpreadHitEffect>(Name, this, &CSpreadHitEffect::AnimationEnd);
}
