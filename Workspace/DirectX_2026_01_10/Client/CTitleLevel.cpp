#include "pch.h"

#include <Engine/CInput.h>


#include "CSceneManager.h"

#include "CTitleLevel.h"

#include "CMDHR_Logo.h"

#include "CCameraObject.h"
#include "CTitleSceneBackground.h"
#include "CTitleSceneCupHeadAndMugMan.h"
#include "CTitlePressButton.h"



#include "CTutorialLevel.h"

USINGNAMESPACE(Client)

CTitleLevel::CTitleLevel()
{

}

CTitleLevel::~CTitleLevel()
{
	CTitleLevel::Free();
}

BOOL Client::CTitleLevel::Init()
{
	__super::Init();

	this->SetSceneType(ELevelType::Type::TitleLevel);

	::SetWindowTextW(g_hWnd, TEXT("Title 씬입니다"));

	GetInput()->AddBindKey("TutorialSceneChange", 'Z');

	{
		mAssetManager->LoadTexture("Tex_Title_BackGround", TEXT("Texture/Level/TitleLevel/Title_Background.png"));
	}

	//// Matrial Setting
	//{
	//	mAssetManager->CreateMaterial("Mat_TitleBackGround");

	//	CMaterial* pMatrial = mAssetManager->FindMaterial("Mat_TitleBackGround");

	//	pMatrial->SetPixelShader("DefaultMaterialShader");
	//	pMatrial->SetSamplerType(ETextureSamplerType::Linear);
	//	pMatrial->AddTexture("Tex_Title_BackGround", TEXT("Texture/Level/TitleLevel/Title_Background.png"), 0);
	//}

	{
		mAssetManager->LoadTexture("Tex_Press_Start_Button", TEXT("Texture/Level/TitleLevel/PressAnyButton.png"));
	}

	/*{
		mAssetManager->CreateMaterial("Mat_Press_Start_Button");

		CMaterial* pMatrial = mAssetManager->FindMaterial("Mat_Press_Start_Button");

		pMatrial->SetPixelShader("DefaultMaterialShader");
		pMatrial->SetSamplerType(ETextureSamplerType::Linear);
		pMatrial->AddTexture("Tex_Press_Start_Button", TEXT("Texture/Level/TitleLevel/PressAnyButton.png"), 0);
	}*/

	{
		mHDMR_LOGO_RenderPtr = CreateObj<CMDHR_Logo>("pMDHR_LOGO");
		mHDMR_LOGO_RenderPtr->SetZOrder(Z_Order::UI);

		mTitleBackGroundRenderPtr = CreateObj<CTitleSceneBackground>("pTitleBackGroundObject");
		mTitleBackGroundRenderPtr->SetZOrder(Engine::Z_Order::Background);

		mCupHeadAndMugManRenderPtr = CreateObj<CTitleSceneCupHeadAndMugMan>("pTitleCupHeadAndMugMan");
		mCupHeadAndMugManRenderPtr->SetZOrder(Engine::Z_Order::Object);

		mPressButtonRenderPtr = CreateObj<CTitlePressButton>("pTitlePressButton");
		mPressButtonRenderPtr->SetZOrder(Engine::Z_Order::UI);

		mCameraRenderPtr = CreateObj<CCameraObject>("pTitleCamera");
		mCameraRenderPtr->SetName("pTitleCamera");
		mCameraRenderPtr->SetCameraLayerType(Client::ECameraLayerType::Nomal);
		mCameraRenderPtr->SetContentCameraType(Client::ECameraType::Nomal);
		mCameraRenderPtr->SetZOrder(Z_Order::Camera);

		// 로고
		mHDMR_LOGO_RenderPtr->SetWorldPos(0.0f, 0.0f, 0.0f);

		// 배경
		mTitleBackGroundRenderPtr->SetWorldPos(0.0f, 0.0f, 0.0f);

		// 캐릭터
		mCupHeadAndMugManRenderPtr->SetWorldPos(0.0f, -58.0f, 0.0f);

		// 버튼
		mPressButtonRenderPtr->SetWorldPos(0.0f, -305.0f, 0.0f);
	}
	return TRUE;
}

BOOL Client::CTitleLevel::Init(const char* FileName)
{
	__super::Init(FileName);

	this->SetSceneType(ELevelType::Type::TitleLevel);

	return TRUE;
}

HRESULT Client::CTitleLevel::Update(FLOAT DeltaTime)
{
	__super::Update(DeltaTime);

	CTitleLevel::ProcessCSceneChangeCheck();

	return S_OK;
}

void CTitleLevel::ProcessCSceneChangeCheck()
{
	if (!mIsChangingScene && GetInput()->IsDown("TutorialSceneChange"))
	{
		// 씬 전환 시작 플래그
		mIsChangingScene = true;

		if (mCameraRenderPtr)
		{
			// std::bind의 역할 : std::bind(&CScene::OnFadeOutFinished, this)는 두 가지 정보를 묶어서 하나의 호출 가능한 객체(Callable Object)로 만든다.
			// 정보 1 (어떤 함수 ? ) : CScene에 정의된 OnFadeOutFinished라는 이름의 함수.
			// 정보 2 (어떤 객체에서 ? ) : this가 가리키는 객체(실제로는 CTitleLevel 객체).
			//mCameraRenderPtr->StartFadeOut(std::bind(&CScene::OnFadeOutFinished, this));

			CSceneManager::Get_Instance()->ChangeSceneWithFade<CTutorialLevel>();

		}
		else
		{
			CTitleLevel::OnFadeOutFinished();
		}
	}
}

void CTitleLevel::OnFadeOutFinished()
{
	// 카메라가 없으면 즉시 씬 전환
	CSceneManager::Get_Instance()->ReserveChangeScene([]()
		{
			return new CTutorialLevel;
		});
}

HRESULT CTitleLevel::SceneDebugRender(FLOAT DeltaTime)
{
	__super::SceneDebugRender(DeltaTime);

	return S_OK;
}

void CTitleLevel::SoundFree()
{
	ASSET_MGR->GetSoundManager()->Stop("mus_dlc_title");
}

void CTitleLevel::Free()
{
	SoundFree();
}

