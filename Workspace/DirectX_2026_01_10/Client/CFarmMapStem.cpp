#include "pch.h"

#include "CFarmMapStem.h"

USINGNAMESPACE(Engine)
USINGNAMESPACE(Client)

CFarmMapStem::CFarmMapStem()
	:CSceneObject()
{

}

CFarmMapStem::CFarmMapStem(const CFarmMapStem& Prototype)
	:CSceneObject(Prototype)
{

}

CFarmMapStem::CFarmMapStem(CFarmMapStem&& Prototype) noexcept
	:CSceneObject(Prototype)
{

}

CFarmMapStem::~CFarmMapStem()
{

}

BOOL CFarmMapStem::Init()
{
	CSceneObject::Init();

	mSprite = CreateComponent<Engine::CSpriteComponent>();

	mSprite->SetTexture("Tex_Farm_Stem");

	mSprite->SetTint(1.0f, 1.0f, 1.0f);

	mSprite->SetOpacity(mOpcity);

	mSprite->SetPivot({ 0.5f, 0.5f });

	mSprite->SetWorldScale({ 1280.f, 720.f });

	mSprite->SetZOrder(Engine::FarmZorder::BACKGROUND_C);

	SetRootComponent(mSprite);

	return TRUE;
}

BOOL CFarmMapStem::Init(const char* FileName)
{
	CSceneObject::Init(FileName);

	return TRUE;
}

HRESULT CFarmMapStem::PreUpdate(FLOAT DeltaTime)
{
	CSceneObject::PreUpdate(DeltaTime);

	return S_OK;
}

HRESULT CFarmMapStem::Update(FLOAT DeltaTime)
{
	CSceneObject::Update(DeltaTime);

	return S_OK;
}

HRESULT CFarmMapStem::PostUpdate(FLOAT DeltaTime)
{
	CSceneObject::PostUpdate(DeltaTime);

	return S_OK;
}

HRESULT CFarmMapStem::Collision(FLOAT DeltaTime)
{
	CSceneObject::Collision(DeltaTime);

	return S_OK;
}

HRESULT CFarmMapStem::PreRender(FLOAT DeltaTime)
{
	CSceneObject::PreRender(DeltaTime);

	return S_OK;
}

HRESULT CFarmMapStem::Render(FLOAT DeltaTime)
{
	CSceneObject::Render(DeltaTime);

	return S_OK;
}

HRESULT CFarmMapStem::PostRender(FLOAT DeltaTime)
{
	CSceneObject::PostRender(DeltaTime);

	return S_OK;
}

CFarmMapStem* CFarmMapStem::Clone()
{
	return new CFarmMapStem(*this);
}

HRESULT CFarmMapStem::SceneDebugRender(FLOAT DeltaTime)
{
	CSceneObject::SceneDebugRender(DeltaTime);


	return S_OK;
}
