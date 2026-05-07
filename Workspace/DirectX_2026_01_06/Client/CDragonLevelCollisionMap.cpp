#include "pch.h"
#include <Engine/CScene.h>
#include <Engine/CTexture.h>

#include "CDragonLevelCollisionMap.h"

USINGNAMESPACE(Engine)
USINGNAMESPACE(Client)

CDragonLevelCollisionMap::CDragonLevelCollisionMap()
	:CSceneObject()
{

}

CDragonLevelCollisionMap::CDragonLevelCollisionMap(const CDragonLevelCollisionMap& Prototype)
	:CSceneObject(Prototype)
{

}

CDragonLevelCollisionMap::CDragonLevelCollisionMap(CDragonLevelCollisionMap&& Prototype) noexcept
	:CSceneObject(Prototype)
{

}

CDragonLevelCollisionMap::~CDragonLevelCollisionMap()
{

}

BOOL CDragonLevelCollisionMap::Init()
{
	CSceneObject::Init();

	mSprite = CreateComponent<Engine::CSpriteComponent>();
	mPixelCollider = CreateComponent<Engine::CColliderPixel>();

	mSprite->SetTexture("Tex_Dragon_PixelMap", TEXT("Texture\\Level\\Dragon\\BossDragonLevel_B\\Dragon_ColMap.png"));

	mSprite->SetOpacity(mOpcity);
	mSprite->SetTint(1.0f, 1.0f, 1.0f);
	mSprite->SetPivot(Engine::FVector2D(0.5f, 0.5f));

	CTexture* pTexture = m_Scene->GetAssetManager()->FindTexture("Tex_Dragon_PixelMap");
	if (pTexture)
	{
		const FTextureInfo* texInfo = pTexture->GetTexture(0);
		FLOAT fWidth = static_cast<FLOAT>(texInfo->Width);
		FLOAT fHeight = static_cast<FLOAT>(texInfo->Height);
		this->mSprite->SetWorldScale({ fWidth, fHeight });
	}

	mPixelCollider->SetPixelMap("Tex_Dragon_PixelMap");
	mPixelCollider->ClearCollisionColors();

	mPixelCollider->AddCollisionColor({ 0, 0, 0, 255 });

	mPixelCollider->SetCollisionProfile("DragonLevelPixelCollisionMap");

	SetRootComponent(mSprite);

	mSprite->AddChild(mPixelCollider);
	mSprite->SetZOrder(Engine::DragonZorder::BACKGUOUND_COLMAP);

	mPixelCollider->SetZOrder(Engine::DragonZorder::BACKGUOUND_COLMAP);

	return TRUE;
}

BOOL CDragonLevelCollisionMap::Init(const char* FileName)
{
	CSceneObject::Init(FileName);

	return TRUE;
}

HRESULT CDragonLevelCollisionMap::PreUpdate(FLOAT DeltaTime)
{
	CSceneObject::PreUpdate(DeltaTime);

	mSprite->SetOpacity(mOpcity);

	return S_OK;
}

HRESULT CDragonLevelCollisionMap::Update(FLOAT DeltaTime)
{
	CSceneObject::Update(DeltaTime);

	return S_OK;
}

HRESULT CDragonLevelCollisionMap::PostUpdate(FLOAT DeltaTime)
{
	CSceneObject::PostUpdate(DeltaTime);

	return S_OK;
}

HRESULT CDragonLevelCollisionMap::PreRender(FLOAT DeltaTime)
{
	CSceneObject::PreRender(DeltaTime);

	return S_OK;
}

HRESULT CDragonLevelCollisionMap::Render(FLOAT DeltaTime)
{
	CSceneObject::Render(DeltaTime);

	return S_OK;
}

HRESULT CDragonLevelCollisionMap::PostRender(FLOAT DeltaTime)
{
	CSceneObject::PostRender(DeltaTime);

	return S_OK;
}

HRESULT CDragonLevelCollisionMap::SceneDebugRender(FLOAT DeltaTime)
{
	CSceneObject::SceneDebugRender(DeltaTime);

#ifdef _DEBUG
	ImGui::Begin("Opacity");

	ImGui::SliderFloat("Opcity", &mOpcity, 0.0f, 1.0f);

	ImGui::End();
#endif // _DEBUG

	return S_OK;
}
