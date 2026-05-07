#include "pch.h"
#include <Engine/CSpriteComponent.h>
#include <Engine/CAnimation2D.h>
#include <Engine/CAudioComponent.h>

#include "CPeashotDeathEffect.h"

CPeashotDeathEffect::CPeashotDeathEffect()
	: CBaseEffect()
	
{
}

CPeashotDeathEffect::CPeashotDeathEffect(const CPeashotDeathEffect& Obj)
	: CBaseEffect(Obj)
{
}

CPeashotDeathEffect::CPeashotDeathEffect(CPeashotDeathEffect&& Obj)
	: CBaseEffect(Obj)
{
}

CPeashotDeathEffect::~CPeashotDeathEffect()
{
}

BOOL CPeashotDeathEffect::Init()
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

HRESULT CPeashotDeathEffect::Update(float DeltaTime)
{
	CBaseEffect::Update(DeltaTime);

	return S_OK;
}

void CPeashotDeathEffect::AnimationEnd()
{
	if (mLoop == false)
	{
		this->Destroy();
	}
}

void CPeashotDeathEffect::SetAnimation(const std::string& Name, float PlayTime, float PlayRate, bool Loop, bool Reverse)
{
	this->mLoop = Loop;

	this->mAnimation->AddSequence(Name, PlayTime, PlayRate, Loop, Reverse);
	this->mAnimation->SetEndFunction<CPeashotDeathEffect>(Name, this, &CPeashotDeathEffect::AnimationEnd);
}
