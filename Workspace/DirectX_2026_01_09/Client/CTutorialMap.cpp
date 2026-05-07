#include "pch.h"
#include <Engine/CScene.h>
#include <Engine/CTexture.h>

#include "CTutorialMap.h"

USINGNAMESPACE(Engine)
USINGNAMESPACE(Client)

CTutorialMap::CTutorialMap()
	:CSceneObject()
{
}

CTutorialMap::CTutorialMap(const CTutorialMap& Prototype)
	:CSceneObject(Prototype)
{
}

CTutorialMap::CTutorialMap(CTutorialMap&& Prototype) noexcept
	:CSceneObject(Prototype)
{
}

CTutorialMap::~CTutorialMap()
{

}

BOOL CTutorialMap::Init()
{
	__super::Init();

	this->mSprite = CreateComponent<Engine::CSpriteComponent>();
	this->mSprite->SetTexture("Tex_Tutorial_Map");
	this->mSprite->SetZOrder(Engine::Z_Order::Background);
	this->mSprite->SetTint(1.0f, 1.0f, 1.0f);
	this->mSprite->SetOpacity(1.0f);
	this->mSprite->SetPivot(0.5f, 0.5f);
	this->mSprite->SetWorldScale(1280.0f, 720.0f);

	

	CTexture* pTexture = m_Scene->GetAssetManager()->FindTexture("Tex_Tutorial_Map");
	if (pTexture)
	{
		const FTextureInfo* texInfo = pTexture->GetTexture(0);
		FLOAT fWidth = static_cast<FLOAT>(texInfo->Width);
		FLOAT fHeight = static_cast<FLOAT>(texInfo->Height);
		this->mSprite->SetWorldScale(fWidth, fHeight, 0.0f);
	}

	this->SetRootComponent(mSprite);

	return TRUE;
}

BOOL CTutorialMap::Init(const char* FileName)
{
	__super::Init(FileName);

	return TRUE;
}

HRESULT CTutorialMap::PreUpdate(FLOAT DeltaTime)
{
	__super::PreUpdate(DeltaTime);

	return S_OK;
}

HRESULT CTutorialMap::Update(FLOAT DeltaTime)
{
	__super::Update(DeltaTime);

	return S_OK;
}

HRESULT CTutorialMap::PostRender(FLOAT DeltaTime)
{
	__super::PostRender(DeltaTime);

	return S_OK;
}

HRESULT CTutorialMap::SceneDebugRender(FLOAT DeltaTime)
{
	__super::SceneDebugRender(DeltaTime);

	return S_OK;
}
