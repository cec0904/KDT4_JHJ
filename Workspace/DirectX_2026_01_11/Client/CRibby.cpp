#include "pch.h"
#include "CRibby.h"

USINGNAMESPACE(Engine)
USINGNAMESPACE(Client)

CRibby::CRibby()
	:CSceneObject()
{

}

CRibby::CRibby(const CRibby& Prototype)
	:CSceneObject(Prototype)
{

}

CRibby::CRibby(CRibby&& Prototype) noexcept
	:CSceneObject(Prototype)
{

}

CRibby::~CRibby()
{

}

BOOL CRibby::Init()
{
	CSceneObject::Init();


	mSprite = CreateComponent<Engine::CSpriteComponent>();
	mBody = CreateComponent<Engine::CColliderSphere2D>();


	SetRootComponent(mSprite);

	mSprite->AddChild(mBody);
	mSprite->SetPivot(0.5f, 0.5f);

	mBody->SetRadius(50.0f);

	mSprite->SetTexture("Tex_BlueBox");
	mSprite->SetTint(1.0f, 1.0f, 1.0f);
	mSprite->SetOpacity(1.0f);

	mAnimation = mSprite->CreateAnimation2D<CAnimation2D>();

	mAnimation->AddSequence("RIBBY", 0.5f, 1.0f, true, false);

	mAnimation->ChangeAnimation("RIBBY");

	mSprite->SetWorldScale(512.0f, 512.0f);
	mBody->SetCollisionProfile("STATIC_OBJECT");

	mSprite->SetZOrder(Engine::Z_Order::Object);

	mBody->SetZOrder(Engine::Z_Order::Collider);

	return TRUE;
}

BOOL CRibby::Init(const char* FileName)
{
	CSceneObject::Init(FileName);

	return TRUE;
}

HRESULT CRibby::PreUpdate(FLOAT DeltaTime)
{
	CSceneObject::PreUpdate(DeltaTime);

	return S_OK;
}

HRESULT CRibby::Update(FLOAT DeltaTime)
{
	CSceneObject::Update(DeltaTime);

	return S_OK;
}

HRESULT CRibby::PostUpdate(FLOAT DeltaTime)
{
	CSceneObject::PostUpdate(DeltaTime);

	return S_OK;
}

HRESULT CRibby::Collision(FLOAT DeltaTime)
{
	CSceneObject::Collision(DeltaTime);

	return S_OK;
}

HRESULT CRibby::PreRender(FLOAT DeltaTime)
{
	CSceneObject::PreRender(DeltaTime);

	return S_OK;
}

HRESULT CRibby::Render(FLOAT DeltaTime)
{
	CSceneObject::Render(DeltaTime);

	return S_OK;
}

HRESULT CRibby::PostRender(FLOAT DeltaTime)
{
	CSceneObject::PostRender(DeltaTime);

	return S_OK;
}

CRibby* CRibby::Clone()
{
	return new CRibby(*this);
}

HRESULT CRibby::SceneDebugRender(FLOAT DeltaTime)
{
	CSceneObject::SceneDebugRender(DeltaTime);

	return S_OK;
}
