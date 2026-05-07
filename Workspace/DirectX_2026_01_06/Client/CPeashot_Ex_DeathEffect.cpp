#include "pch.h"
#include <Engine/CSpriteComponent.h>
#include <Engine/CAnimation2D.h>
#include <Engine/CAudioComponent.h>

#include "CPeashot_Ex_DeathEffect.h"

CPeashot_Ex_DeathEffect::CPeashot_Ex_DeathEffect()
	: CBaseEffect()

{
}

CPeashot_Ex_DeathEffect::CPeashot_Ex_DeathEffect(const CPeashot_Ex_DeathEffect& Obj)
	: CBaseEffect(Obj)
{
}

CPeashot_Ex_DeathEffect::CPeashot_Ex_DeathEffect(CPeashot_Ex_DeathEffect&& Obj)
	: CBaseEffect(Obj)
{
}

CPeashot_Ex_DeathEffect::~CPeashot_Ex_DeathEffect()
{
}

BOOL CPeashot_Ex_DeathEffect::Init()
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

HRESULT CPeashot_Ex_DeathEffect::Update(float DeltaTime)
{
	CBaseEffect::Update(DeltaTime);

	return S_OK;
}

void CPeashot_Ex_DeathEffect::AnimationEnd()
{
	if (mLoop == false)
	{
		Destroy();
	}
}

void CPeashot_Ex_DeathEffect::SetAnimation(const std::string& Name, float PlayTime, float PlayRate, bool Loop, bool Reverse)
{
	this->mLoop = Loop;

	this->mAnimation->AddSequence(Name, PlayTime, PlayRate, Loop, Reverse);
	this->mAnimation->SetEndFunction<CPeashot_Ex_DeathEffect>(Name, this, &CPeashot_Ex_DeathEffect::AnimationEnd);
}
