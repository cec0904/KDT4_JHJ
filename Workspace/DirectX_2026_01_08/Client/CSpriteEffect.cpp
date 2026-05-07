#include "pch.h"
#include <Engine/CSpriteComponent.h>
#include <Engine/CAnimation2D.h>
#include <Engine/CAudioComponent.h>

#include "CSpriteEffect.h"

USINGNAMESPACE(Engine)
USINGNAMESPACE(Client)

CSpriteEffect::CSpriteEffect()
{

}

CSpriteEffect::CSpriteEffect(const CSpriteEffect& Obj)
	: CSceneObject(Obj)
{

}

CSpriteEffect::CSpriteEffect(CSpriteEffect&& Obj)
	: CSceneObject(Obj)
{

}

CSpriteEffect::~CSpriteEffect()
{

}

BOOL CSpriteEffect::Init()
{
	__super::Init();

	this->mRoot = CreateComponent<CSpriteComponent>();
	this->mRoot->SetPivot(0.5f, 0.5f);
	this->SetRootComponent(mRoot);

	this->mAnimation = this->mRoot->CreateAnimation2D<CAnimation2D>();

	this->mAudio = CreateComponent<CAudioComponent>();
	this->mAudio->SetSound("Hit");
	this->mRoot->AddChild(mAudio);
	this->mRoot->SetZOrder(Engine::Z_Order::Effect);

	return TRUE;
}

HRESULT CSpriteEffect::Update(float DeltaTime)
{
	__super::Update(DeltaTime);

	


	return S_OK;
}

void CSpriteEffect::AnimationEnd()
{
	if (mLoop == false)
	{
		Destroy();
	}
}

void CSpriteEffect::SetAnimation(const std::string& Name, 
	float PlayTime, 
	float PlayRate, 
	bool Loop, 
	bool Reverse)
{
	this->mLoop = Loop;

	this->mAnimation->AddSequence(Name, PlayTime, PlayRate, Loop, Reverse);
	this->mAnimation->SetEndFunction<CSpriteEffect>(Name, this, &CSpriteEffect::AnimationEnd);
}
