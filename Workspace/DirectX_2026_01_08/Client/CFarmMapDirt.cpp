#include "pch.h"
#include "CFarmMapDirt.h"

USINGNAMESPACE(Engine)
USINGNAMESPACE(Client)

CFarmMapDirt::CFarmMapDirt()
	:CSceneObject()
{

}

CFarmMapDirt::CFarmMapDirt(const CFarmMapDirt& Prototype)
	:CSceneObject(Prototype)
{

}

CFarmMapDirt::CFarmMapDirt(CFarmMapDirt&& Prototype) noexcept
	:CSceneObject(Prototype)
{

}

CFarmMapDirt::~CFarmMapDirt()
{

}

BOOL CFarmMapDirt::Init()
{
	CSceneObject::Init();

	mSprite = CreateComponent<Engine::CSpriteComponent>();
	mSprite->SetTexture("Tex_Farm_Dirt");
	mSprite->SetOpacity(mOpcity);
	mSprite->SetTint(1.0f, 1.0f, 1.0f);
	mSprite->SetPivot({0.5f, 0.5f});

	mSprite->SetZOrder(Engine::FarmZorder::BACKGROUND_B);
	mSprite->SetWorldScale(1280.f, 720.f);

	SetRootComponent(mSprite);

	return TRUE;
}

BOOL CFarmMapDirt::Init(const char* FileName)
{
	CSceneObject::Init(FileName);

	return TRUE;
}

HRESULT CFarmMapDirt::PreUpdate(FLOAT DeltaTime)
{
	CSceneObject::PreUpdate(DeltaTime);

	return S_OK;
}

HRESULT CFarmMapDirt::Update(FLOAT DeltaTime)
{
	CSceneObject::Update(DeltaTime);

	return S_OK;
}

HRESULT CFarmMapDirt::PostUpdate(FLOAT DeltaTime)
{
	CSceneObject::PostUpdate(DeltaTime);

	return S_OK;
}

HRESULT CFarmMapDirt::Collision(FLOAT DeltaTime)
{
	CSceneObject::Collision(DeltaTime);

	return S_OK;
}

HRESULT CFarmMapDirt::PreRender(FLOAT DeltaTime)
{
	CSceneObject::PreRender(DeltaTime);

	return S_OK;
}

HRESULT CFarmMapDirt::Render(FLOAT DeltaTime)
{
	CSceneObject::Render(DeltaTime);

	return S_OK;
}

HRESULT CFarmMapDirt::PostRender(FLOAT DeltaTime)
{
	CSceneObject::PostRender(DeltaTime);

	return S_OK;
}

CFarmMapDirt* CFarmMapDirt::Clone()
{
	return new CFarmMapDirt(*this);
}

HRESULT CFarmMapDirt::SceneDebugRender(FLOAT DeltaTime)
{
	CSceneObject::SceneDebugRender(DeltaTime);

	return S_OK;
}
