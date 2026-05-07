#include "pch.h"
#include "CFarmMapFront.h"

USINGNAMESPACE(Engine)
USINGNAMESPACE(Client)

CFarmMapFront::CFarmMapFront()
	: CSceneObject()
{

}

CFarmMapFront::CFarmMapFront(const CFarmMapFront& Prototype)
	: CSceneObject(Prototype)
{

}

CFarmMapFront::CFarmMapFront(CFarmMapFront&& Prototype) noexcept
	: CSceneObject(Prototype)
{

}

CFarmMapFront::~CFarmMapFront()
{

}

BOOL CFarmMapFront::Init()
{
	CSceneObject::Init();

	this->mSprite = CreateComponent<CSpriteComponent>();
	this->mSprite->SetTint(1.0f, 1.0f, 1.0f);
	this->mSprite->SetTexture("Tex_Farm_Front");
	this->mSprite->SetOpacity(mOpcity);
	this->mSprite->SetPivot({ 0.5f, 0.5f });
	this->mSprite->SetWorldScale({ 1280.f, 720.f });
	this->mSprite->SetZOrder(Engine::FarmZorder::BACKGROUND_E);

	SetRootComponent(mSprite);

	return TRUE;
}

BOOL CFarmMapFront::Init(const char* FileName)
{
	CSceneObject::Init(FileName);

	return TRUE;
}

HRESULT CFarmMapFront::PreUpdate(FLOAT DeltaTime)
{
	CSceneObject::PreUpdate(DeltaTime);

	return S_OK;
}

HRESULT CFarmMapFront::Update(FLOAT DeltaTime)
{
	CSceneObject::Update(DeltaTime);

	return S_OK;
}

HRESULT CFarmMapFront::PostUpdate(FLOAT DeltaTime)
{
	CSceneObject::PostUpdate(DeltaTime);

	return S_OK;
}

HRESULT CFarmMapFront::Collision(FLOAT DeltaTime)
{
	CSceneObject::Collision(DeltaTime);

	return S_OK;
}

HRESULT CFarmMapFront::PreRender(FLOAT DeltaTime)
{
	CSceneObject::PreRender(DeltaTime);

	return S_OK;
}

HRESULT CFarmMapFront::Render(FLOAT DeltaTime)
{
	CSceneObject::Render(DeltaTime);

	return S_OK;
}

HRESULT CFarmMapFront::PostRender(FLOAT DeltaTime)
{
	CSceneObject::PostRender(DeltaTime);

	return S_OK;
}

CFarmMapFront* CFarmMapFront::Clone()
{
	return new CFarmMapFront(*this);
}

HRESULT CFarmMapFront::SceneDebugRender(FLOAT DeltaTime)
{
	CSceneObject::SceneDebugRender(DeltaTime);

	return E_NOTIMPL;
}
