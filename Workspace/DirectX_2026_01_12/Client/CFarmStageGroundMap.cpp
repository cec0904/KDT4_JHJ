#include "pch.h"
#include "CFarmStageGroundMap.h"

CFarmStageGroundMap::CFarmStageGroundMap()
	: CSceneObject()
{
}

CFarmStageGroundMap::CFarmStageGroundMap(const CFarmStageGroundMap& Prototype)
	: CSceneObject()
{
}

CFarmStageGroundMap::CFarmStageGroundMap(CFarmStageGroundMap&& Prototype) noexcept
	: CSceneObject()
{
}

CFarmStageGroundMap::~CFarmStageGroundMap()
{
}

BOOL CFarmStageGroundMap::Init()
{
	CSceneObject::Init();

	mSprite = CreateComponent<Engine::CSpriteComponent>();

	mSprite->SetTexture("Tex_Farm_Ground");
	mSprite->SetPivot(0.5f, 0.5f);
	mSprite->SetWorldScale(1280.f, 720.f);
	mSprite->SetTint(1.0f, 1.0f, 1.0f);
	mSprite->SetOpacity(mOpcity);

	SetRootComponent(mSprite);
	mSprite->SetZOrder(Engine::FarmZorder::BACKGROUND_D);

	return TRUE;
}

BOOL CFarmStageGroundMap::Init(const char* FileName)
{
	CSceneObject::Init(FileName);

	return TRUE;
}

HRESULT CFarmStageGroundMap::Update(FLOAT DeltaTime)
{
	CSceneObject::Update(DeltaTime);

	return TRUE;
}

HRESULT CFarmStageGroundMap::PreUpdate(FLOAT DeltaTime)
{
	CSceneObject::PreUpdate(DeltaTime);

	return TRUE;
}

HRESULT CFarmStageGroundMap::PostUpdate(FLOAT DeltaTime)
{
	CSceneObject::PostUpdate(DeltaTime);

	return TRUE;
}

HRESULT CFarmStageGroundMap::Collision(FLOAT DeltaTime)
{
	CSceneObject::Collision(DeltaTime);

	return TRUE;
}

HRESULT CFarmStageGroundMap::PreRender(FLOAT DeltaTime)
{
	CSceneObject::PreRender(DeltaTime);

	return TRUE;
}

HRESULT CFarmStageGroundMap::Render(FLOAT DeltaTime)
{
	CSceneObject::Render(DeltaTime);

	return TRUE;
}

HRESULT CFarmStageGroundMap::PostRender(FLOAT DeltaTime)
{
	CSceneObject::PostRender(DeltaTime);

	return TRUE;
}

CFarmStageGroundMap* CFarmStageGroundMap::Clone()
{
	return new CFarmStageGroundMap(*this);
}

HRESULT CFarmStageGroundMap::SceneDebugRender(FLOAT DeltaTime)
{
	CSceneObject::SceneDebugRender(DeltaTime);

	return TRUE;
}
