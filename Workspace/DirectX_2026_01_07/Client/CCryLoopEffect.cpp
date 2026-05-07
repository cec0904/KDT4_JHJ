#include "pch.h"
#include "CCryLoopEffect.h"

USINGNAMESPACE(Engine)
USINGNAMESPACE(Client)

CCryLoopEffect::CCryLoopEffect()
	: CBaseEffect()
	, mbIsStopping(false)
{
}

CCryLoopEffect::CCryLoopEffect(const CCryLoopEffect& Obj)
	: CBaseEffect(Obj)
	, mbIsStopping(false)
{
}

CCryLoopEffect::CCryLoopEffect(CCryLoopEffect&& Obj)
	: CBaseEffect(Obj)
	, mbIsStopping(false)
{
}

CCryLoopEffect::~CCryLoopEffect()
{
}

BOOL CCryLoopEffect::Init()
{
	CBaseEffect::Init();

	// 렌더러 설정
	mRenderPtr = CreateComponent<Engine::CSpriteComponent>();
	mRenderPtr->SetTexture("DebugTex", TEXT("Texture\\Debug\\NSet.png"), 0);
	mRenderPtr->SetWorldScale(1259.7f, 779.0f);
	mRenderPtr->SetZOrder(Engine::FarmZorder::BOSS_CRY_EFFECT);
	mRenderPtr->SetPivot(0.5f, 0.5f);

	// 충돌체 (필요 시)
	mBody = CreateComponent<Engine::CColliderSphere2D>();
	mBody->SetRadius(30.0f);
	mBody->SetZOrder(Engine::Z_Order::Collider);
	mBody->SetCollisionProfile("CollisionDebug");
	mRenderPtr->AddChild(mBody);

	this->SetRootComponent(mRenderPtr);

	// 애니메이션 생성
	mAnimation = mRenderPtr->CreateAnimation2D<CAnimation2D>();

	// 시퀀스 등록 (AnimationManager에 이미 등록된 것 가정)
	// ONION_CRY_START_EFFECT: 5프레임 (0~4)
	mAnimation->AddSequence("ONION_CRY_START_EFFECT", 0.3f, 1.0f, false, false);
	// ONION_CRY_LOOP_EFFECT: 4프레임, 반복
	mAnimation->AddSequence("ONION_CRY_LOOP_EFFECT", 0.3f, 1.0f, true, false);
	// ONION_CRY_END_EFFECT: 7프레임
	mAnimation->AddSequence("ONION_CRY_END_EFFECT", 0.3f, 1.0f, false, false);

	// [핵심] Start 애니메이션의 마지막 프레임(4번)에 Notify 등록
	// 참고 코드: LeftTearRenderer->SetFrameCallback("onion_tear_start", 4, [...]
	mAnimation->AddNotify("ONION_CRY_START_EFFECT", 4, this, &CCryLoopEffect::OnStartAnimLastFrame);

	// End 애니메이션이 끝나면 객체 파괴
	mAnimation->SetEndFunction("ONION_CRY_END_EFFECT", this, &CCryLoopEffect::OnEndAnimFinished);

	// 처음엔 Start 재생
	mAnimation->ChangeAnimation("ONION_CRY_START_EFFECT");

	return TRUE;
}

HRESULT CCryLoopEffect::Update(float DeltaTime)
{
	CBaseEffect::Update(DeltaTime);
	return S_OK;
}

void CCryLoopEffect::SetFlip(bool bFlip)
{
	if (mRenderPtr)
	{
		mRenderPtr->SetFlip(bFlip);
	}
}

void CCryLoopEffect::SetStartPostion(const Engine::FVector3D& PlayerPos)
{
	this->SetRelativePos(PlayerPos);
}

// 외부(보스)에서 호출: 이제 그만 울고 End 애니메이션 재생
void CCryLoopEffect::StopLoopEffect()
{
	// 이미 종료 중이면 무시
	if (mbIsStopping)
		return;

	mbIsStopping = true;
	mAnimation->ChangeAnimation("ONION_CRY_END_EFFECT");
}

// [Notify 콜백] Start 애니메이션의 4번 프레임에서 호출됨
void CCryLoopEffect::OnStartAnimLastFrame()
{
	// Start가 끝났으니 Loop로 전환
	mAnimation->ChangeAnimation("ONION_CRY_LOOP_EFFECT");
}

// [EndFunction 콜백] End 애니메이션이 끝나면 호출됨
void CCryLoopEffect::OnEndAnimFinished()
{
	this->Destroy();
}