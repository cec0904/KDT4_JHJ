#include "pch.h"
#include <Engine/CScene.h>

#include "CCupHead.h"
#include "CFireWorkC.h"

USINGNAMESPACE(Engine)
USINGNAMESPACE(Client)

CFireWorkC::CFireWorkC()
{

}

CFireWorkC::~CFireWorkC()
{

}

BOOL CFireWorkC::Init()
{
	CSceneObject::Init();
	mRenderer = CreateComponent<CSpriteComponent>();
	SetRootComponent(mRenderer);
	mRenderer->SetTexture("Tex_GreenBox", TEXT("Texture\\DebugImage\\GreenBox.png"));
	mRenderer->SetAutoSize();
	mRenderer->SetPivot({ 0.5f, 0.5f });

	mAnimation = mRenderer->CreateAnimation2D<CAnimation2D>();

	// 애니메이션 시퀀스 등록
	mAnimation->AddSequence("FireWork_C_Move", 1.0f, 1.0f, true, false);

	mAnimation->AddSequence("FireWork_Jump_Intro", 0.5f, 1.0f, false, false);

	mAnimation->AddSequence("FireWork_Jump_Inter", 0.2f, 1.0f, false, false);

	mAnimation->AddSequence("FireWork_Jump_Loop", 0.5f, 1.0f, true, false);

	mAnimation->ChangeAnimation("FireWork_C_Move");


	mCollider = CreateComponent<CColliderOBB2D>();
	mCollider->SetBoxSize(40.f, 60.f);
	mCollider->SetCollisionProfile("Monster");
	mCollider->SetCollisionBeginFunc(this, &CFireWorkC::OnCollisionBegin);

	mRenderer->AddChild(mCollider);

	mJumpWaitTimer.TimerInit(Engine::CGameEngineRandom::MainRandom.RandomFloat(0.5f, 2.0f));

	// 초기 상태 설정
	mState = EState::Move;

	return TRUE;
}

HRESULT CFireWorkC::Update(FLOAT DeltaTime)
{
	CSceneObject::Update(DeltaTime);

	switch (mState)
	{
	case EState::Move:
		// 이동 상태: 앞으로 전진
		AddWorldPos(FVector3D::Right * 200.0f * DeltaTime);

		mJumpWaitTimer.UpdateTime(DeltaTime);

		if (mJumpWaitTimer.IsReadyTime())
		{
			// (이동 멈춤)
			// 타이머가 되면 JumpIntro 상태로 전환 
			mState = EState::JumpIntro;
			mAnimation->ChangeAnimation("FireWork_Jump_Intro");
		}
		break;

	case EState::JumpIntro:
		if (mAnimation->IsAnimationEnd())
		{
			mState = EState::JumpInter;
			mAnimation->ChangeAnimation("FireWork_Jump_Inter");
			JumpToPlayer();
		}
		break;

	case EState::JumpInter:

		mVelocity.y -= mGravity * DeltaTime;
		AddWorldPos(mVelocity * DeltaTime);

		if (mAnimation->IsAnimationEnd())
		{
			// Inter가 끝나면 Jump_Loop로 전환
			mState = EState::JumpLoop;
			mAnimation->ChangeAnimation("FireWork_Jump_Loop");
		}
		break;

	case EState::JumpLoop:

		mVelocity.y -= mGravity * DeltaTime;
		AddWorldPos(mVelocity * DeltaTime);
		break;
	}

	// 화면 밖으로 나가면 제거 (Y축 아래로 떨어지거나 X축 밖으로 나감)
	if (GetWorldPosition().y < -600.0f || GetWorldPosition().x < -1200.0f)
	{
		Destroy();
	}

	return S_OK;
}

void CFireWorkC::JumpToPlayer()
{
	// 플레이어 위치 찾기
	CSceneObject* pPlayer = m_Scene->FindObjectFromType<Client::CCupHead>();

	Engine::FVector3D TargetPos;
	if (pPlayer)
	{
		TargetPos = pPlayer->GetWorldPosition();
	}
	else
	{
		// 플레이어가 없으면 현재 위치 기준 약간 앞쪽으로 설정
		TargetPos = GetWorldPosition() + FVector3D(-200.0f, 0.0f, 0.0f);
	}

	Engine::FVector3D StartPos = GetWorldPosition();

	// X축 거리와 방향 계산
	float DistX = TargetPos.x - StartPos.x;

	// 체공 시간 설정 
	float AirTime = 1.5f;

	// 수평 속도: 거리 / 시간
	float VelX = DistX / AirTime;

	float JumpPower = 1200.0f;

	mVelocity = { VelX, JumpPower, 0.0f };
}

void CFireWorkC::OnCollisionBegin(const Engine::FVector3D& HitPoint, Engine::CColliderBase* Dest)
{
	// 피격 로직
}