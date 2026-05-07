#include "pch.h"
#include "CTree_Island.h"

USINGNAMESPACE(Engine)
USINGNAMESPACE(Client)

CTree_Island::CTree_Island()
	:CSceneObject()
{

}

CTree_Island::CTree_Island(const CTree_Island& Prototype)
	:CSceneObject(Prototype)
{

}

CTree_Island::CTree_Island(CTree_Island&& Prototype) noexcept
	:CSceneObject(Prototype)
{

}

CTree_Island::~CTree_Island()
{

}

BOOL CTree_Island::Init()
{
	CSceneObject::Init();

	mSprite = CreateComponent<Engine::CSpriteComponent>();
	mBody = CreateComponent<Engine::CColliderOBB2D>();


	SetRootComponent(mSprite);

	mSprite->AddChild(mBody);
	mSprite->SetPivot(0.5f, 0.5f);

	mBody->SetBoxSize(100.0f, 100.0f);

	mSprite->SetTexture("Tex_Tree_Island");
	mSprite->SetTint(1.0f, 1.0f, 1.0f);
	mSprite->SetOpacity(1.0f);

	mSprite->SetWorldScale(280.0f, 432.0f);
	mBody->SetCollisionProfile("STATIC_OBJECT");

	mSprite->SetZOrder(Engine::Z_Order::Object);

	mBody->SetZOrder(Engine::Z_Order::Collider);

	return TRUE;
}

BOOL CTree_Island::Init(const char* FileName)
{
	CSceneObject::Init(FileName);

	return TRUE;
}

HRESULT CTree_Island::PreUpdate(FLOAT DeltaTime)
{
	CSceneObject::PreUpdate(DeltaTime);

	return S_OK;
}

HRESULT CTree_Island::Update(FLOAT DeltaTime)
{
	CSceneObject::Update(DeltaTime);

	return S_OK;
}

HRESULT CTree_Island::PostUpdate(FLOAT DeltaTime)
{
	CSceneObject::PostUpdate(DeltaTime);

	return S_OK;
}

HRESULT CTree_Island::Collision(FLOAT DeltaTime)
{
	CSceneObject::Collision(DeltaTime);

	return S_OK;
}

HRESULT CTree_Island::PreRender(FLOAT DeltaTime)
{
	CSceneObject::PreRender(DeltaTime);

	return S_OK;
}

HRESULT CTree_Island::Render(FLOAT DeltaTime)
{
	CSceneObject::Render(DeltaTime);

	return S_OK;
}

HRESULT CTree_Island::PostRender(FLOAT DeltaTime)
{
	CSceneObject::PostRender(DeltaTime);

	return S_OK;
}

CTree_Island* CTree_Island::Clone()
{
	return new CTree_Island(*this);
}

HRESULT CTree_Island::SceneDebugRender(FLOAT DeltaTime)
{
	CSceneObject::SceneDebugRender(DeltaTime);

	return S_OK;
}
