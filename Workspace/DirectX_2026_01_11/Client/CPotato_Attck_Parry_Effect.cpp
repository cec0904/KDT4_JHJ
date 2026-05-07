#include "pch.h"
#include "CPotato_Attck_Parry_Effect.h"

USINGNAMESPACE(Engine)
USINGNAMESPACE(Client)

CPotato_Attck_Parry_Effect::CPotato_Attck_Parry_Effect()
	:CBaseEffect()
{

}

CPotato_Attck_Parry_Effect::CPotato_Attck_Parry_Effect(const CPotato_Attck_Parry_Effect& Obj)
	:CBaseEffect(Obj)
{

}

CPotato_Attck_Parry_Effect::CPotato_Attck_Parry_Effect(CPotato_Attck_Parry_Effect&& Obj)
	:CBaseEffect(Obj)
{

}

CPotato_Attck_Parry_Effect::~CPotato_Attck_Parry_Effect()
{

}


BOOL CPotato_Attck_Parry_Effect::Init()
{
	CBaseEffect::Init();

	mRenderPtr = CreateComponent<Engine::CSpriteComponent>();
	mBody = CreateComponent<Engine::CColliderSphere2D>();

	mBody->SetRadius(10.0f);
	mBody->SetZOrder(Engine::Z_Order::Collider);

	mRenderPtr->SetTexture("Tex_GreenBox", TEXT("Texture\\DebugImage\\GreenBox.png"));
	mRenderPtr->SetWorldScale(256.0f, 256.0f);
	mRenderPtr->SetZOrder(Engine::Z_Order::Effect);

	mRenderPtr->AddChild(mBody);
	mRenderPtr->SetPivot(0.5f, 0.5f);

	mAnimation = mRenderPtr->CreateAnimation2D<CAnimation2D>();
	mAnimation->AddSequence("POTATO_ATTACK_PARRY_DESTROY", 0.5f, 1.0f, false, false);

	mAnimation->ChangeAnimation("POTATO_ATTACK_PARRY_DESTROY");

	this->SetRootComponent(mRenderPtr);

	mBody->SetCollisionProfile("CollisionDebug");

	return TRUE;
}

HRESULT CPotato_Attck_Parry_Effect::Update(float DeltaTime)
{
	CBaseEffect::Update(DeltaTime);
	this->CPotato_Attck_Parry_Effect::DeathCheck();

	return S_OK;
}

void CPotato_Attck_Parry_Effect::SetFlip(bool bFlip)
{
	if (mRenderPtr)
	{
		mRenderPtr->SetFlip(bFlip);
	}
}

void CPotato_Attck_Parry_Effect::DeathCheck()
{
	if (true == mAnimation->IsAnimationEnd())
	{
		this->Destroy();
	}
}

void CPotato_Attck_Parry_Effect::SetStartPostion(const Engine::FVector3D& PlayerPos)
{
	this->SetRelativePos(PlayerPos);
}
