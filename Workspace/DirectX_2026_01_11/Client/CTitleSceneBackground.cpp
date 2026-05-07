#include "pch.h"

#include <Engine/CTexture.h>
#include <Engine/CScene.h>
#include <Engine/CAsset.h>
#include <Engine/CSceneAssetManager.h> 

#include "CTitleSceneBackground.h"



USINGNAMESPACE(Client)

Client::CTitleSceneBackground::CTitleSceneBackground()
	: CSceneObject()
{

}

Client::CTitleSceneBackground::CTitleSceneBackground(const CTitleSceneBackground& Prototype)
	: CSceneObject(Prototype)
{

}

Client::CTitleSceneBackground::CTitleSceneBackground(CTitleSceneBackground&& Prototype) noexcept
	: CSceneObject(Prototype)
{

}

Client::CTitleSceneBackground::~CTitleSceneBackground()
{

}

BOOL CTitleSceneBackground::Init()
{
	CSceneObject::Init();

	mSprite = CreateComponent<Engine::CSpriteComponent>();

	mSprite->SetTexture("Tex_Title_BackGround", 0);
	mSprite->SetPivot(0.5f, 0.5f);
	mSprite->SetOpacity(1.0f);

	mSprite->SetWorldPos(0.f, 0.f, 0.0f);

	CTexture* pTexture = m_Scene->GetAssetManager()->FindTexture("Tex_Title_BackGround");

	FLOAT fWidth = static_cast<FLOAT>(pTexture->GetTexture()->Width);
	FLOAT fHeight = static_cast<FLOAT>(pTexture->GetTexture()->Height);

	mSprite->SetWorldScale(fWidth, fHeight, 0.0f);

	SetRootComponent(mSprite);

	return TRUE;
}

BOOL CTitleSceneBackground::Init(const char* FileName)
{
	CSceneObject::Init(FileName);

	return TRUE;
}


