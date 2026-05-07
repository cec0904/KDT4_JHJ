#include "pch.h"
#include <Engine/CDevice.h>

#include "CFarmStageBackMap.h"

USINGNAMESPACE(Engine)
USINGNAMESPACE(Client)

CFarmStageBackMap::CFarmStageBackMap()
	:CSceneObject()
{

}

CFarmStageBackMap::CFarmStageBackMap(const CFarmStageBackMap& Prototype)
	:CSceneObject(Prototype)
{

}

CFarmStageBackMap::CFarmStageBackMap(CFarmStageBackMap&& Prototype) noexcept
	:CSceneObject(Prototype)
{
}

CFarmStageBackMap::~CFarmStageBackMap()
{

}

BOOL CFarmStageBackMap::Init()
{
	CSceneObject::Init();

	mSprite = CreateComponent<Engine::CSpriteComponent>();
	mSprite->SetOpacity(mOpcity);
	mSprite->SetTint(1.0f, 1.0f, 1.0f);
	mSprite->SetPivot(0.5f, 0.5f);
	mSprite->SetWorldScale(1280.f, 720.f);

	mSprite->SetZOrder(Engine::FarmZorder::BACKGROUND_A);

	mSprite->SetTexture("Tex_Farm_Back");

	SetRootComponent(mSprite);

	return TRUE;
}

BOOL CFarmStageBackMap::Init(const char* FileName)
{
	CSceneObject::Init(FileName);

	return TRUE;
}

HRESULT CFarmStageBackMap::PreUpdate(FLOAT DeltaTime)
{
	CSceneObject::PreUpdate(DeltaTime);

	return S_OK;
}

HRESULT CFarmStageBackMap::Update(FLOAT DeltaTime)
{
	CSceneObject::Update(DeltaTime);

	return S_OK;
}

HRESULT CFarmStageBackMap::PostUpdate(FLOAT DeltaTime)
{
	CSceneObject::PostUpdate(DeltaTime);

	return S_OK;
}

HRESULT CFarmStageBackMap::Collision(FLOAT DeltaTime)
{
	CSceneObject::Collision(DeltaTime);

	return S_OK;
}

HRESULT CFarmStageBackMap::PreRender(FLOAT DeltaTime)
{
	CSceneObject::PreRender(DeltaTime);

	return S_OK;
}

HRESULT CFarmStageBackMap::Render(FLOAT DeltaTime)
{
	CSceneObject::Render(DeltaTime);

	return S_OK;
}

HRESULT CFarmStageBackMap::PostRender(FLOAT DeltaTime)
{
	CSceneObject::PostRender(DeltaTime);

	return S_OK;
}

CFarmStageBackMap* CFarmStageBackMap::Clone()
{
	return new CFarmStageBackMap(*this);
}

HRESULT CFarmStageBackMap::SceneDebugRender(FLOAT DeltaTime)
{
	CSceneObject::SceneDebugRender(DeltaTime);

	return S_OK;
}
