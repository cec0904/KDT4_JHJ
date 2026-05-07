#include "pch.h"
#include <Engine/CScene.h>

#include "CCupHead.h"
#include "CFireWorkB.h"

USINGNAMESPACE(Engine)
USINGNAMESPACE(Client)

CFireWorkB::CFireWorkB()
{

}

CFireWorkB::~CFireWorkB()
{

}

BOOL CFireWorkB::Init()
{
	CSceneObject::Init();
	mRenderer = CreateComponent<CSpriteComponent>();
	SetRootComponent(mRenderer);

	mRenderer->SetTexture("Tex_GreenBox", TEXT("Texture\\DebugImage\\GreenBox.png"));

	mRenderer->SetAutoSize();

	mRenderer->SetPivot({ 0.5f, 0.5f });

	mRenderer->SetZOrder(Engine::DragonZorder::FireWork);

	mAnimation = mRenderer->CreateAnimation2D<CAnimation2D>();
	// B타입 애니메이션
	mAnimation->AddSequence("FireWork_B_Move", 1.0f, 1.0f, true, false);
	//mAnimation->AddSequence("FireBaby_A_Jump", 0.1f, 1.0f, true, false);

	mAnimation->ChangeAnimation("FireWork_B_Move");


	mCollider = CreateComponent<CColliderSphere2D>();
	mCollider->SetRadius(50.f);
	mCollider->SetCollisionProfile("FireWorkCommon");

	mCollider->SetZOrder(Engine::DragonZorder::Debug);

	mCollider->SetCollisionBeginFunc(this, &CFireWorkB::OnCollisionBegin);

	mRenderer->AddChild(mCollider);

	// B타입은 조금 더 빨리 점프?
	//mJumpWaitTimer.TimerInit(Engine::CGameEngineRandom::MainRandom.RandomFloat(0.5f, 1.5f));

	return TRUE;
}

HRESULT CFireWorkB::Update(FLOAT DeltaTime)
{
	CSceneObject::Update(DeltaTime);

	CFireWorkB::Update_FireWork_B_State(DeltaTime);
	
	return S_OK;
}

void CFireWorkB::JumpToPlayer()
{
	mIsJumping = true;

	mAnimation->ChangeAnimation("FireBaby_A_Jump");

	// 플레이어 방향 계산
	CSceneObject* pPlayer = m_Scene->FindObjectFromType<Client::CCupHead>();

	float DirX = -1.0f;

	if (pPlayer && pPlayer->GetWorldPosition().x > GetWorldPosition().x)
	{
		DirX = 1.0f;
	}

	// A타입 점프 특성 (예: 높게)
	mVelocity = { DirX * 300.0f, 900.0f, 0.0f };
}

void CFireWorkB::Update_FireWork_B_State(float DeltaTime)
{
	AddWorldPos(FVector3D::Right * CCupHeadGameDataBase::DataAcess.FIREWORK_SPEED * DeltaTime);

	/*if (mIsJumping)
	{
		mVelocity.y -= mGravity * DeltaTime;
		AddWorldPos(mVelocity * DeltaTime);
	}
	else
	{
		AddWorldPos(FVector3D::Right * 200.0f * DeltaTime);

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
}

void CFireWorkB::OnCollisionBegin(const Engine::FVector3D& HitPoint, Engine::CColliderBase* Dest)
{
	// 피격 로직
}