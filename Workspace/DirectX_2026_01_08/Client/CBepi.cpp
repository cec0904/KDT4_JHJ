#include "pch.h"
#include "CBepi.h"

USINGNAMESPACE(Engine)
USINGNAMESPACE(Client)

CBepi::CBepi()
	:CSceneObject()
{
}

CBepi::CBepi(const CBepi& Prototype)
	:CSceneObject(Prototype)
{
}

CBepi::CBepi(CBepi&& Prototype) noexcept
	:CSceneObject(Prototype)
{
}

CBepi::~CBepi()
{
}

BOOL CBepi::Init()
{
	CSceneObject::Init();

	mSprite = CreateComponent<Engine::CSpriteComponent>();
	mBody = CreateComponent<Engine::CColliderOBB2D>();


	SetRootComponent(mSprite);

	mSprite->AddChild(mBody);
	mSprite->SetPivot(0.5f, 0.5f);

	mBody->SetBoxSize(100.0f, 100.0f);

	mSprite->SetTexture("Tex_BlueBox");
	mSprite->SetTint(1.0f, 1.0f, 1.0f);
	mSprite->SetOpacity(1.0f);

	mAnimation = mSprite->CreateAnimation2D<CAnimation2D>();

	mAnimation->AddSequence("BEPI");
	mAnimation->ChangeAnimation("BEPI");

	mSprite->SetWorldScale(300.0f, 300.0f);
	mBody->SetCollisionProfile("STATIC_OBJECT");

	mSprite->SetZOrder(Engine::Z_Order::Object);

	mBody->SetZOrder(Engine::Z_Order::Collider);

	return TRUE;
}

BOOL CBepi::Init(const char* FileName)
{
	CSceneObject::Init(FileName);

	return TRUE;
}

HRESULT CBepi::PreUpdate(FLOAT DeltaTime)
{
	CSceneObject::PreUpdate(DeltaTime);

	return S_OK;
}

HRESULT CBepi::Update(FLOAT DeltaTime)
{
	CSceneObject::Update(DeltaTime);

	return S_OK;
}

HRESULT CBepi::PostUpdate(FLOAT DeltaTime)
{
	CSceneObject::PostUpdate(DeltaTime);

	return S_OK;
}

HRESULT CBepi::Collision(FLOAT DeltaTime)
{
	CSceneObject::Collision(DeltaTime);

	return S_OK;
}

HRESULT CBepi::PreRender(FLOAT DeltaTime)
{
	CSceneObject::PreRender(DeltaTime);

	return S_OK;
}

HRESULT CBepi::Render(FLOAT DeltaTime)
{
	CSceneObject::Render(DeltaTime);

	return S_OK;
}

HRESULT CBepi::PostRender(FLOAT DeltaTime)
{
	CSceneObject::PostRender(DeltaTime);

	return S_OK;
}

CBepi* CBepi::Clone()
{
	return new CBepi(*this);
}

HRESULT CBepi::SceneDebugRender(FLOAT DeltaTime)
{
	CSceneObject::SceneDebugRender(DeltaTime);

	return S_OK;
}
