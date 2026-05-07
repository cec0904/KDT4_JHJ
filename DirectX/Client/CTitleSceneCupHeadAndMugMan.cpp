#include "pch.h"
#include <Engine/CTexture.h>
#include <Engine/CScene.h>
#include <Engine/CAsset.h>
#include <Engine/CSceneAssetManager.h> 

#include "CTitleSceneCupHeadAndMugMan.h"

USINGNAMESPACE(Client)

Client::CTitleSceneCupHeadAndMugMan::CTitleSceneCupHeadAndMugMan()
	: CSceneObject()
{

}

Client::CTitleSceneCupHeadAndMugMan::CTitleSceneCupHeadAndMugMan(const CTitleSceneCupHeadAndMugMan& Prototype)
	: CSceneObject(Prototype)
{

}

Client::CTitleSceneCupHeadAndMugMan::CTitleSceneCupHeadAndMugMan(CTitleSceneCupHeadAndMugMan&& Prototype) noexcept
	: CSceneObject(Prototype)
{

}

Client::CTitleSceneCupHeadAndMugMan::~CTitleSceneCupHeadAndMugMan()
{

}

BOOL Client::CTitleSceneCupHeadAndMugMan::Init()
{
	CSceneObject::Init();

	mMesh = CreateComponent<Engine::CStaticMeshComponent>();

	mMesh->SetMesh("CenterTexRect");
	mMesh->SetMaterial(0, "Mat_CupHeadAndMugMan");
	mMesh->SetShader("StaticMeshShader");
	mMesh->SetOpacity(0, 1.0f);

	mMesh->SetWorldPos(0.0f, 0.0f, 0.0f);

	CTexture* pTexture = m_Scene->GetAssetManager()->FindTexture("Tex_CupHead_And_MugMan");

	FLOAT fWidth = static_cast<FLOAT>(pTexture->GetTexture()->Width);
	FLOAT fHeight = static_cast<FLOAT>(pTexture->GetTexture()->Height);

	mMesh->SetWorldScale(fWidth, fHeight, 0.0f);

	SetRootComponent(mMesh);

	

	return TRUE;
}

BOOL Client::CTitleSceneCupHeadAndMugMan::Init(const char* FileName)
{
	CSceneObject::Init(FileName);

	return TRUE;
}
