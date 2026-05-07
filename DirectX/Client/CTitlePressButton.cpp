#include "pch.h"

#include <Engine/CTexture.h>
#include <Engine/CScene.h>
#include <Engine/CAsset.h>
#include <Engine/CSceneAssetManager.h> 

#include "CTitlePressButton.h"

USINGNAMESPACE(Engine)

CTitlePressButton::CTitlePressButton()
	: CSceneObject()
{
}

CTitlePressButton::CTitlePressButton(const CTitlePressButton& Prototype)
	: CSceneObject(Prototype)
{
}

CTitlePressButton::CTitlePressButton(CTitlePressButton&& Prototype) noexcept
	: CSceneObject(Prototype)
{
}

CTitlePressButton::~CTitlePressButton()
{

}

BOOL CTitlePressButton::Init()
{
	__super::Init();

	mMesh = CreateComponent<Engine::CStaticMeshComponent>();

	mMesh->SetMesh("CenterTexRect");
	mMesh->SetMaterial(0, "Mat_Press_Start_Button");
	mMesh->SetShader("StaticMeshShader");
	mMesh->SetOpacity(0, 1.0f);

	mMesh->SetWorldPos(0.f, 0.f, 0.0f);

	CTexture* pTexture = m_Scene->GetAssetManager()->FindTexture("Tex_Press_Start_Button");

	FLOAT fWidth = static_cast<FLOAT>(pTexture->GetTexture()->Width);
	FLOAT fHeight = static_cast<FLOAT>(pTexture->GetTexture()->Height);

	mMesh->SetWorldScale(fWidth, fHeight, 0.0f);

	SetRootComponent(mMesh);

	return TRUE;
}

BOOL CTitlePressButton::Init(const char* FileName)
{
	__super::Init(FileName);

	return TRUE;
}

HRESULT CTitlePressButton::Update(FLOAT DeltaTime)
{
	

	mTimeAcc += DeltaTime;

	if (mTimeAcc >= mReadyTime)
	{
		mMesh->SetOpacity(0, 1.0f);

		mTimeAcc = 0.0f;

	}
	else
	{
		mMesh->SetOpacity(0, 1.0f);
	}

	return S_OK;
}
