#include "pch.h"
#include "CFireWorkLeader.h"

USINGNAMESPACE(Engine)
USINGNAMESPACE(Client)

CFireWorkLeader::CFireWorkLeader()
{

}
CFireWorkLeader::~CFireWorkLeader()
{

}

BOOL CFireWorkLeader::Init()
{
	CSceneObject::Init();
	mRenderer = CreateComponent<CSpriteComponent>();
	SetRootComponent(mRenderer);

	mRenderer->SetTexture("Tex_GreenBox", TEXT("Texture\\DebugImage\\GreenBox.png"));
	mRenderer->SetAutoSize();
	mRenderer->SetPivot({ 0.5f, 0.5f });
	mRenderer->SetZOrder(Engine::DragonZorder::FireWork);

	mAnimation = mRenderer->CreateAnimation2D<CAnimation2D>();
	// 리더 전용 애니메이션
	mAnimation->AddSequence("FireWork_Leader_Move", 1.0f, 1.0f, true, false);
	mAnimation->ChangeAnimation("FireWork_Leader_Move");


	mCollider = CreateComponent<CColliderSphere2D>();
	mCollider->SetRadius(50.f);
	mCollider->SetCollisionProfile("FireWorkCommon");

	mCollider->SetZOrder(Engine::DragonZorder::Debug);

	mCollider->SetCollisionBeginFunc(this, &CFireWorkLeader::OnCollisionBegin);

	mRenderer->AddChild(mCollider);

	return TRUE;
}

HRESULT CFireWorkLeader::Update(FLOAT DeltaTime)
{
	CSceneObject::Update(DeltaTime);
	// 리더는 계속 직진
	AddWorldPos(FVector3D::Right * CCupHeadGameDataBase::DataAcess.FIREWORK_SPEED * DeltaTime);

	if (GetWorldPosition().x < -1200.0f)
	{
		Destroy();
	}

	return S_OK;
}

void CFireWorkLeader::OnCollisionBegin(const Engine::FVector3D& HitPoint, Engine::CColliderBase* Dest)
{
	// 피격 로직
}