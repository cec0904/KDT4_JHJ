#include "pch.h"
#include <Engine/CScene.h>

#include "CCupHead.h"
#include "CFireWorkA.h"

USINGNAMESPACE(Engine)
USINGNAMESPACE(Client)

CFireWorkA::CFireWorkA()
{

}

CFireWorkA::~CFireWorkA()
{

}

BOOL CFireWorkA::Init()
{
	CSceneObject::Init();
	mRenderer = CreateComponent<CSpriteComponent>();
	SetRootComponent(mRenderer);

	mRenderer->SetTexture("Tex_GreenBox", TEXT("Texture\\DebugImage\\GreenBox.png"));
	// A타입 애니메이션

	mRenderer->SetAutoSize();
	mRenderer->SetPivot({ 0.5f, 0.5f });
	mRenderer->SetZOrder(Engine::DragonZorder::FireWork);

	mAnimation = mRenderer->CreateAnimation2D<CAnimation2D>();

	mAnimation->AddSequence("FireWork_A_Move", 1.0f, 1.0f, true, false);
	mAnimation->ChangeAnimation("FireWork_A_Move");
	

	mCollider = CreateComponent<CColliderOBB2D>();
	mRenderer->AddChild(mCollider);
	mCollider->SetBoxSize(40.f, 60.f);
	mCollider->SetCollisionProfile("Monster");
	mCollider->SetCollisionBeginFunc(this, &CFireWorkA::OnCollisionBegin);

	// A타입은 조금 더 빨리 점프? (예: 0.5 ~ 1.5초)
	//mJumpWaitTimer.TimerInit(Engine::CGameEngineRandom::MainRandom.RandomFloat(0.5f, 1.5f));

	return TRUE;
}

HRESULT CFireWorkA::Update(FLOAT DeltaTime)
{
	CSceneObject::Update(DeltaTime);

	
	AddWorldPos(FVector3D::Right * 200.0f * DeltaTime);

	/*mJumpWaitTimer.UpdateTime(DeltaTime);

	if (mJumpWaitTimer.IsReadyTime())
	{
		JumpToPlayer();
	}*/

	/*if (mIsJumping)
	{
		mVelocity.y -= mGravity * DeltaTime;
		AddWorldPos(mVelocity * DeltaTime);
	}
	else
	{
		AddWorldPos(FVector3D::Left * 200.0f * DeltaTime);

		mJumpWaitTimer.UpdateTime(DeltaTime);

		if (mJumpWaitTimer.IsReadyTime())
		{
			JumpToPlayer();
		}
	}*/

	if (GetWorldPosition().y < -600.0f)
	{
		Destroy();
	}

	return S_OK;
}

void CFireWorkA::JumpToPlayer()
{
	//mIsJumping = true;

	//mAnimation->ChangeAnimation("FireBaby_A_Jump");

	//// 플레이어 방향 계산
	//CSceneObject* pPlayer = m_Scene->FindObjectFromType<Client::CCupHead>();

	//float DirX = -1.0f;

	//if (pPlayer && pPlayer->GetWorldPosition().x > GetWorldPosition().x)
	//{
	//	DirX = 1.0f;
	//}

	//// A타입 점프 특성 (예: 높게)
	//mVelocity = { DirX * 300.0f, 900.0f, 0.0f };
}

void CFireWorkA::OnCollisionBegin(const Engine::FVector3D& HitPoint, Engine::CColliderBase* Dest)
{
	// 피격 로직
}