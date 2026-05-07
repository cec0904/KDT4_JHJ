#include "pch.h"
#include <Engine/CSpriteComponent.h>
#include <Engine/CAnimation2D.h>
#include <Engine/CAudioComponent.h>

#include "CPeashotSparkEffect.h"

USINGNAMESPACE(Engine)
USINGNAMESPACE(Client)

CPeashotSparkEffect::CPeashotSparkEffect()
	: CBaseEffect()
	, m_FollowTarget(nullptr)
	, m_LocalOffset(0, 0)
	, m_bIsPooled(false)
{
}

CPeashotSparkEffect::CPeashotSparkEffect(const CPeashotSparkEffect& Obj)
	: CBaseEffect(Obj)
	, m_FollowTarget(nullptr)
	, m_LocalOffset(0, 0)
	, m_bIsPooled(false)
{
}

CPeashotSparkEffect::CPeashotSparkEffect(CPeashotSparkEffect&& Obj)
	: CBaseEffect(Obj)
	, m_FollowTarget(nullptr)
	, m_LocalOffset(0, 0)
	, m_bIsPooled(false)
{
}

CPeashotSparkEffect::~CPeashotSparkEffect()
{
}

BOOL CPeashotSparkEffect::Init()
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

HRESULT CPeashotSparkEffect::Update(float DeltaTime)
{
	CBaseEffect::Update(DeltaTime);

	// ✅ 추적 대상이 있으면 따라가기!
	if (m_FollowTarget != nullptr)
	{
		FVector3D targetPos = m_FollowTarget->GetWorldPosition();
		this->SetWorldPos(targetPos.x + m_LocalOffset.x, targetPos.y + m_LocalOffset.y);
	}

	return TRUE;
}

void CPeashotSparkEffect::AnimationEnd()
{
	if (mLoop == false)
	{
		StopFollowing();
		Destroy();
	}
}

void CPeashotSparkEffect::SetAnimation(const std::string& Name, float PlayTime, float PlayRate, bool Loop, bool Reverse)
{
	this->mLoop = Loop;

	this->mAnimation->AddSequence(Name, PlayTime, PlayRate, Loop, Reverse);
	this->mAnimation->SetEndFunction<CPeashotSparkEffect>(Name, this, &CPeashotSparkEffect::AnimationEnd);
}

// ===== 추적 시스템 구현 =====
void CPeashotSparkEffect::SetFollowTarget(Engine::CSceneComponent* target, float offsetX, float offsetY)
{
	m_FollowTarget = target;
	m_LocalOffset = FVector2D(offsetX, offsetY);
}

void CPeashotSparkEffect::StopFollowing()
{
	m_FollowTarget = nullptr;
	m_LocalOffset = FVector2D(0, 0);
}