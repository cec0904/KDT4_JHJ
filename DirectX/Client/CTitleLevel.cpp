#include "pch.h"
#include "CTitleLevel.h"

#include "CTitleSceneBackground.h"
#include "CTitleSceneCupHeadAndMugMan.h"
#include "CTitlePressButton.h"

USINGNAMESPACE(Client)

CTitleLevel::CTitleLevel()
{

}

CTitleLevel::~CTitleLevel()
{

}

BOOL Client::CTitleLevel::Init()
{
	__super::Init();

	::SetWindowTextW(g_hWnd, TEXT("Title 씬입니다"));

	// Matrial Setting
	{
		mAssetManager->CreateMaterial("Mat_TitleBackGround");

		CMaterial* pMatrial = mAssetManager->FindMaterial("Mat_TitleBackGround");

		pMatrial->SetPixelShader("DefaultMaterialShader");
		pMatrial->SetSamplerType(ETextureSamplerType::Linear);
		pMatrial->AddTexture("Tex_Title_BackGround", TEXT("Texture/Level/TitleLevel/Title_Background.png"), 0);
	}

	{
		mAssetManager->CreateMaterial("Mat_CupHeadAndMugMan");

		CMaterial* pMatrial = mAssetManager->FindMaterial("Mat_CupHeadAndMugMan");

		pMatrial->SetPixelShader("DefaultMaterialShader");
		pMatrial->SetSamplerType(ETextureSamplerType::Linear);
		pMatrial->AddTexture("Tex_CupHead_And_MugMan", TEXT("Texture/Level/TitleLevel/Title_Animation_001.png"), 0);
	}

	{
		mAssetManager->CreateMaterial("Mat_Press_Start_Button");

		CMaterial* pMatrial = mAssetManager->FindMaterial("Mat_Press_Start_Button");

		pMatrial->SetPixelShader("DefaultMaterialShader");
		pMatrial->SetSamplerType(ETextureSamplerType::Linear);
		pMatrial->AddTexture("Tex_Press_Start_Button", TEXT("Texture/Level/TitleLevel/PressAnyButton.png"), 0);
	}

	{
		CTitlePressButton* pTitlePressButton = CreateObj<CTitlePressButton>("pTitlePressButton");
		pTitlePressButton->SetWorldPos(0.0f, -305.0f, 0.0f);

		CTitleSceneCupHeadAndMugMan* pTitleCupHeadAndMugMan = CreateObj<CTitleSceneCupHeadAndMugMan>("pTitleCupHeadAndMugMan");
		pTitleCupHeadAndMugMan->SetWorldPos(0.0f, -58.0f, 0.0f);


		CTitleSceneBackground* pTitleBackGroundObject = CreateObj<CTitleSceneBackground>("pTitleBackGroundObject");
		pTitleBackGroundObject->SetWorldPos(0.0f, 0.0f, 0.0f);
	}

	return TRUE;
}

BOOL Client::CTitleLevel::Init(const char* FileName)
{
	__super::Init(FileName);

	return TRUE;
}

HRESULT Client::CTitleLevel::Update(FLOAT DeltaTime)
{
	__super::Update(DeltaTime);

	return S_OK;
}


