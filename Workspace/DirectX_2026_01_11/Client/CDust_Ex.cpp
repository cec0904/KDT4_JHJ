#include "pch.h"
#include "CDust_Ex.h"


USINGNAMESPACE(Engine)
USINGNAMESPACE(Client)

Client::CDust_Ex::CDust_Ex()
	:Client::CBaseEffect()
{

}

Client::CDust_Ex::CDust_Ex(const CDust_Ex& _Effect)
	:Client::CBaseEffect(_Effect)
{

}

Client::CDust_Ex::CDust_Ex(CDust_Ex&& _Effect)
	:Client::CBaseEffect(_Effect)
{

}

Client::CDust_Ex::~CDust_Ex()
{

}

BOOL Client::CDust_Ex::Init()
{
	CSceneObject::Init();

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
	mAnimation->AddSequence("EX_Dust", 1.0f, 1.0f, false, false);

	mAnimation->ChangeAnimation("EX_Dust");

	this->SetRootComponent(mRenderPtr);

	mBody->SetCollisionProfile("CollisionDebug");

	return TRUE;
}

HRESULT Client::CDust_Ex::Update(FLOAT DeltaTime)
{
	CSceneObject::Update(DeltaTime);

	CDust_Ex::DeathCheck();

	return S_OK;
}

HRESULT Client::CDust_Ex::Render(FLOAT DeltaTime)
{
	CSceneObject::Render(DeltaTime);

	return S_OK;
}

void Client::CDust_Ex::SetFlip(bool bFlip)
{
	if (mRenderPtr)
	{
		mRenderPtr->SetFlip(bFlip);
	}
}

void Client::CDust_Ex::DeathCheck()
{
	if (true == mAnimation->IsAnimationEnd())
	{
		this->Destroy();
	}
}

void Client::CDust_Ex::SetAnimationRotation(CONST float& angle)
{
	if (mAnimation)
	{
		mAnimation->SetAnimationRotation(angle);
	}
}

void Client::CDust_Ex::SetStartPostion(const Engine::FVector3D& PlayerPos)
{
	this->SetRelativePos(PlayerPos);	
}
