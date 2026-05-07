#include "pch.h"
#include <Engine/CSpriteComponent.h>
#include <Engine/CAnimation2D.h>
#include <Engine/CAudioComponent.h>

#include "CSpreadSparkEffect.h"

USINGNAMESPACE(Engine)
USINGNAMESPACE(Client)

CSpreadSparkEffect::CSpreadSparkEffect()
	: CBaseEffect()
	, m_FollowTarget(nullptr)
	, m_LocalOffset(0, 0)
	, m_bIsPooled(false)
{
}

CSpreadSparkEffect::CSpreadSparkEffect(const CSpreadSparkEffect& Obj)
	: CBaseEffect(Obj)
	, m_FollowTarget(nullptr)
	, m_LocalOffset(0, 0)
	, m_bIsPooled(false)
{
}

CSpreadSparkEffect::CSpreadSparkEffect(CSpreadSparkEffect&& Obj)
	: CBaseEffect(Obj)
	, m_FollowTarget(nullptr)
	, m_LocalOffset(0, 0)
	, m_bIsPooled(false)
{
}

CSpreadSparkEffect::~CSpreadSparkEffect()
{
}

BOOL CSpreadSparkEffect::Init()
{
	CBaseEffect::Init();

	this->mRoot = CreateComponent<CSpriteComponent>();
	this->mRoot->SetPivot(0.5f, 0.5f);
	this->SetRootComponent(mRoot);

	this->mAnimation = this->mRoot->CreateAnimation2D<CAnimation2D>();

	this->mAudio = CreateComponent<CAudioComponent>();
	this->mRoot->AddChild(mAudio);
	this->mRoot->SetZOrder(Engine::Z_Order::Effect);

	return TRUE;
}

HRESULT CSpreadSparkEffect::Update(float DeltaTime)
{
	CBaseEffect::Update(DeltaTime);

	if (m_FollowTarget != nullptr)
	{
		FVector3D targetPos = m_FollowTarget->GetWorldPosition();
		this->SetWorldPos(targetPos.x + m_LocalOffset.x, targetPos.y + m_LocalOffset.y);
	}

	return TRUE;
}

void CSpreadSparkEffect::AnimationEnd()
{
	if (mLoop == false)
	{
		StopFollowing();
		Destroy();
	}
}

void CSpreadSparkEffect::SetAnimation(const std::string& Name, float PlayTime, float PlayRate, bool Loop, bool Reverse)
{
	this->mLoop = Loop;

	this->mAnimation->AddSequence(Name, PlayTime, PlayRate, Loop, Reverse);
	this->mAnimation->SetEndFunction<CSpreadSparkEffect>(Name, this, &CSpreadSparkEffect::AnimationEnd);
}

void CSpreadSparkEffect::SetFollowTarget(Engine::CSceneComponent* target, float offsetX, float offsetY)
{
	m_FollowTarget = target;
	m_LocalOffset = FVector2D(offsetX, offsetY);
}

void CSpreadSparkEffect::StopFollowing()
{
	m_FollowTarget = nullptr;
	m_LocalOffset = FVector2D(0, 0);
}