#include "pch.h"
#include "COverWorldFlag.h"

USINGNAMESPACE(Engine)
USINGNAMESPACE(Client)

COverWorldFlag::COverWorldFlag()
	:	CSceneObject()
{
}

COverWorldFlag::COverWorldFlag(const COverWorldFlag& Prototype)
	:	CSceneObject(Prototype)
{
}

COverWorldFlag::COverWorldFlag(COverWorldFlag&& Prototype) noexcept
	: CSceneObject(Prototype)
{
}

COverWorldFlag::~COverWorldFlag()
{
}

BOOL COverWorldFlag::Init()
{
	CSceneObject::Init();

	mSprite = CreateComponent<Engine::CSpriteComponent>();
	mBody = CreateComponent<Engine::CColliderOBB2D>();
	

	SetRootComponent(mSprite);

	mSprite->AddChild(mBody);
	mSprite->SetPivot(0.5f, 0.5f);

	

	mSprite->SetTexture("Tex_CBoat");
	mSprite->SetTint(1.0f, 1.0f, 1.0f);
	mSprite->SetOpacity(1.0f);

	mSprite->SetWorldScale(149.0f, 220.0f);

	mAnimation = mSprite->CreateAnimation2D<Engine::CAnimation2D>();
	mAnimation->AddSequence("COVERWORLD_FLAG", 1.0f, 1.0f, true, false);
	mAnimation->ChangeAnimation("COVERWORLD_FLAG");

	mBody->SetCollisionProfile("STATIC_OBJECT");
	mBody->SetBoxSize(50.0f, 50.0f);
	mBody->SetRelativePos(-35.0f, -100.0f);

	mSprite->SetZOrder(Engine::Z_Order::Object);

	mBody->SetZOrder(Engine::Z_Order::Collider);

	return TRUE;
}

BOOL COverWorldFlag::Init(const char* FileName)
{
	CSceneObject::Init(FileName);

	return TRUE;
}

HRESULT COverWorldFlag::PreUpdate(FLOAT DeltaTime)
{
	CSceneObject::PreUpdate(DeltaTime);

	/*if (CCupHeadGameDataBase::DataAcess.bCFarmLevelClear == true)
	{
		COverWorldFlag::OnceEnable(true);
	}*/

	return S_OK;
}

HRESULT COverWorldFlag::Update(FLOAT DeltaTime)
{
	CSceneObject::Update(DeltaTime);

	return S_OK;
}

HRESULT COverWorldFlag::PostUpdate(FLOAT DeltaTime)
{
	CSceneObject::PostUpdate(DeltaTime);

	return S_OK;
}

HRESULT COverWorldFlag::Collision(FLOAT DeltaTime)
{
	CSceneObject::Collision(DeltaTime);

	return S_OK;
}

HRESULT COverWorldFlag::PreRender(FLOAT DeltaTime)
{
	CSceneObject::PreRender(DeltaTime);

	return S_OK;
}

HRESULT COverWorldFlag::Render(FLOAT DeltaTime)
{
	CSceneObject::Render(DeltaTime);

	return S_OK;
}

HRESULT COverWorldFlag::PostRender(FLOAT DeltaTime)
{
	CSceneObject::PostRender(DeltaTime);

	return S_OK;
}

COverWorldFlag* COverWorldFlag::Clone()
{
	return new COverWorldFlag(*this);
}

HRESULT COverWorldFlag::SceneDebugRender(FLOAT DeltaTime)
{
	CSceneObject::SceneDebugRender(DeltaTime);

	return S_OK;
}

void COverWorldFlag::SetEnable(const bool& _Active)
{
	this->mSprite->SetEnable(_Active);
	this->mBody->SetEnable(_Active);
}

void COverWorldFlag::OnceEnable(const bool& _Active)
{
	if (false == bIsOnceActive)
	{
		this->mSprite->SetEnable(_Active);
		this->mBody->SetEnable(_Active);
	}
}
