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

	mMesh = CreateComponent<Engine::CStaticMeshComponent>();

	mMesh->SetMesh("CenterTexRect");
	mMesh->SetMaterial(0, "Mat_TitleBackGround");
	mMesh->SetShader("StaticMeshShader");
	mMesh->SetOpacity(0, 1.0f);

	mMesh->SetWorldPos(0.f, 0.f, 0.0f);

	CTexture* pTexture = m_Scene->GetAssetManager()->FindTexture("Tex_Title_BackGround");

	FLOAT fWidth = static_cast<FLOAT>(pTexture->GetTexture()->Width);
	FLOAT fHeight = static_cast<FLOAT>(pTexture->GetTexture()->Height);

	mMesh->SetWorldScale(fWidth, fHeight, 0.0f);

	SetRootComponent(mMesh);

	mCamera = CreateComponent<Engine::CCameraComponent>();
	mCamera->SetProjectionType(eCameraProjectionType::Orthographic);

	mMesh->AddChild(mCamera);

	

	return TRUE;
}

BOOL CTitleSceneBackground::Init(const char* FileName)
{
	CSceneObject::Init(FileName);

	return TRUE;
}


