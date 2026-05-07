#include "pch.h"
#include "CMeteoDustEffect.h"

USINGNAMESPACE(Engine)
USINGNAMESPACE(Client)

Client::CMeteoDustEffect::CMeteoDustEffect()
	:CBaseEffect()
{

}

Client::CMeteoDustEffect::CMeteoDustEffect(const CMeteoDustEffect& Obj)
	:CBaseEffect(Obj)
{

}

Client::CMeteoDustEffect::CMeteoDustEffect(CMeteoDustEffect&& Obj)
	:CBaseEffect(Obj)
{

}

Client::CMeteoDustEffect::~CMeteoDustEffect()
{

}

BOOL Client::CMeteoDustEffect::Init()
{
	CBaseEffect::Init();

	this->mRoot = CreateComponent<CSpriteComponent>();
	this->mRoot->SetPivot(0.5f, 0.5f);
	this->SetRootComponent(mRoot);
	mRoot->SetAutoSize();

	this->mAnimation = this->mRoot->CreateAnimation2D<CAnimation2D>();

	this->mAudio = CreateComponent<CAudioComponent>();
	//오디오 추가해야함
	//this->mAudio->SetSound("Hit");
	this->mRoot->AddChild(mAudio);
	this->mRoot->SetZOrder(Engine::DragonZorder::BackEffect);

	return TRUE;
}

HRESULT Client::CMeteoDustEffect::Update(float DeltaTime)
{
	CBaseEffect::Update(DeltaTime);

	return S_OK;
}

void Client::CMeteoDustEffect::AnimationEnd()
{
	if (mLoop == false)
	{
		Destroy();
	}
}

void Client::CMeteoDustEffect::SetAnimation(const std::string& Name, float PlayTime /*= 1.f*/, float PlayRate /*= 1.f*/, bool Loop /*= false*/, bool Reverse /*= false*/)
{
	this->mLoop = Loop;

	this->mAnimation->AddSequence(Name, PlayTime, PlayRate, Loop, Reverse);
	this->mAnimation->SetEndFunction<CMeteoDustEffect>(Name, this, &CMeteoDustEffect::AnimationEnd);
}
