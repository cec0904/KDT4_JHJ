#include "pch.h"
#include <Engine/CScene.h>
#include <Engine/CTexture.h>

#include "CFarmLevelCollisionMap.h"

USINGNAMESPACE(Engine)
USINGNAMESPACE(Client)

CFarmLevelCollisionMap::CFarmLevelCollisionMap()
	:CSceneObject()
{

}

CFarmLevelCollisionMap::CFarmLevelCollisionMap(const CFarmLevelCollisionMap& Prototype)
	:CSceneObject(Prototype)
{

}

CFarmLevelCollisionMap::CFarmLevelCollisionMap(CFarmLevelCollisionMap&& Prototype) noexcept
	:CSceneObject(Prototype)
{

}

CFarmLevelCollisionMap::~CFarmLevelCollisionMap()
{

}

BOOL CFarmLevelCollisionMap::Init()
{
	CSceneObject::Init();

	mSprite = CreateComponent<Engine::CSpriteComponent>();
	mPixelCollider = CreateComponent<Engine::CColliderPixel>();

	mSprite->SetTexture("Tex_Farm_PixelMap");

	mSprite->SetOpacity(mOpcity);
	mSprite->SetTint(1.0f, 1.0f, 1.0f);
	mSprite->SetPivot(Engine::FVector2D(0.5f, 0.5f));

	CTexture* pTexture = m_Scene->GetAssetManager()->FindTexture("Tex_Farm_PixelMap");
	if (pTexture)
	{
		const FTextureInfo* texInfo = pTexture->GetTexture(0);
		FLOAT fWidth = static_cast<FLOAT>(texInfo->Width);
		FLOAT fHeight = static_cast<FLOAT>(texInfo->Height);
		this->mSprite->SetWorldScale({ fWidth, fHeight });
	}

	mPixelCollider->SetPixelMap("Tex_Farm_PixelMap");

	mPixelCollider->ClearCollisionColors();
	mPixelCollider->AddCollisionColor({ 0, 0, 0, 255 });

	mPixelCollider->SetCollisionProfile("PixelCollision");

	SetRootComponent(mSprite);

	mSprite->AddChild(mPixelCollider);
	mSprite->SetZOrder(Engine::FarmZorder::BACKGROUND_FIXEL);

	mPixelCollider->SetZOrder(Engine::FarmZorder::BACKGROUND_FIXEL);

	return TRUE;
}

BOOL CFarmLevelCollisionMap::Init(const char* FileName)
{
	CSceneObject::Init(FileName);

	return TRUE;
}

HRESULT CFarmLevelCollisionMap::PreUpdate(FLOAT DeltaTime)
{
	CSceneObject::PreUpdate(DeltaTime);

	mSprite->SetOpacity(mOpcity);

	return S_OK;
}

HRESULT CFarmLevelCollisionMap::Update(FLOAT DeltaTime)
{
	CSceneObject::Update(DeltaTime);

	return S_OK;
}

HRESULT CFarmLevelCollisionMap::PostUpdate(FLOAT DeltaTime)
{
	CSceneObject::PostUpdate(DeltaTime);

	return S_OK;
}

HRESULT CFarmLevelCollisionMap::PreRender(FLOAT DeltaTime)
{
	CSceneObject::PreRender(DeltaTime);

	return S_OK;
}

HRESULT CFarmLevelCollisionMap::Render(FLOAT DeltaTime)
{
	CSceneObject::Render(DeltaTime);

	return S_OK;
}

HRESULT CFarmLevelCollisionMap::PostRender(FLOAT DeltaTime)
{
	CSceneObject::PostRender(DeltaTime);

	return S_OK;
}

HRESULT CFarmLevelCollisionMap::SceneDebugRender(FLOAT DeltaTime)
{
	CSceneObject::SceneDebugRender(DeltaTime);

#ifdef _DEBUG
	ImGui::Begin("Opacity");

	ImGui::SliderFloat("Opcity", &mOpcity, 0.0f, 1.0f);

	ImGui::End();
#endif // _DEBUG

	return S_OK;
}
