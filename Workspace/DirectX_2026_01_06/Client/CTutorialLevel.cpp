#include "pch.h"

#include <Engine/CSceneObject.h>
#include <Engine/CInput.h>

#include "CCameraObject.h"

#include "CTutorialCollisionMap.h"

#include "CTutorialLevel.h"

#include "CTutorialMap.h"

#include "CCupHead.h"

#include "CTarget.h"

#include "CParryBase.h"

#include "CParryBeadFirst.h"
#include "CParryBeadSecond.h"
#include "CParryBeadThird.h"

#include "CDoor.h"

#include "CSceneManager.h"

#include "COverWorldLevel.h"

USINGNAMESPACE(Client)

Client::CTutorialLevel::CTutorialLevel()
{

}

Client::CTutorialLevel::~CTutorialLevel()
{
	Free();
}

BOOL Client::CTutorialLevel::Init()
{
	__super::Init();

	this->SetSceneType(ELevelType::Type::TutorialLevel);

	::SetWindowTextW(g_hWnd, TEXT("Tutorial 씬입니다"));

	if (m_bIsTutorialSoundbool == false)
	{
		m_bIsTutorialSoundbool = true;
		Tutorial_SoundOn(true);
	}


	{
		mAssetManager->LoadTexture("Tex_Tutorial_ColMap", TEXT("Texture/Level/TutorialLevel/Tutorial_ColMap.png"));
	}
	// Collision Map Setting
	/*{
		{
			mAssetManager->CreateMaterial("Mat_Tutorial_ColMap");

			CMaterial* material = mAssetManager->FindMaterial("Mat_Tutorial_ColMap");

			material->SetPixelShader("DefaultMaterialShader");
			material->SetSamplerType(ETextureSamplerType::Linear);
			material->AddTexture("Tex_Tutorial_ColMap", TEXT("Texture/Level/TutorialLevel/Tutorial_ColMap.png"), 0);
		}
	}*/

	{
		mAssetManager->LoadTexture("Tex_Tutorial_BackLayer_001", TEXT("Texture/Level/TutorialLevel/Tutorial_BackLayer_001.png"));
	}

	// Tutorial_BackLayer_001
	/*{
		{
			mAssetManager->CreateMaterial("Mat_Tutorial_BackLayer_001");

			CMaterial* material = mAssetManager->FindMaterial("Mat_Tutorial_BackLayer_001");

			material->SetPixelShader("DefaultMaterialShader");
			material->SetSamplerType(ETextureSamplerType::Linear);
			material->AddTexture("Tex_Tutorial_BackLayer_001", TEXT("Texture/Level/TutorialLevel/Tutorial_BackLayer_001.png"), 0);
		}
	}*/

	{
		mAssetManager->LoadTexture("Tex_Tutorial_Map", TEXT("Texture/Level/TutorialLevel/Tutorial_Map.png"));
	}

	//// Texture Map Setting
	//{
	//	{
	//		mAssetManager->CreateMaterial("Mat_Tutorial_Map");

	//		CMaterial* material = mAssetManager->FindMaterial("Mat_Tutorial_Map");

	//		material->SetPixelShader("DefaultMaterialShader");
	//		material->SetSamplerType(ETextureSamplerType::Linear);
	//		material->AddTexture("Tex_Tutorial_Map", TEXT("Texture/Level/TutorialLevel/Tutorial_Map.png"), 0);
	//	}
	//}

	{
		mAssetManager->LoadTexture("Tex_Tutorial_BackLayer_002", TEXT("Texture/Level/TutorialLevel/Tutorial_BackLayer_002.png"));
	}

	//// Tutorial_BackLayer_002
	//{
	//	{
	//		mAssetManager->CreateMaterial("Mat_Tutorial_BackLayer_002");

	//		CMaterial* material = mAssetManager->FindMaterial("Mat_Tutorial_BackLayer_002");

	//		material->SetPixelShader("DefaultMaterialShader");
	//		material->SetSamplerType(ETextureSamplerType::Linear);
	//		material->AddTexture("Tex_Tutorial_BackLayer_002", TEXT("Texture/Level/TutorialLevel/Tutorial_BackLayer_002.png"), 0);
	//	}
	//}

	{
		mAssetManager->LoadTexture("Tex_tutorial_target", TEXT("Texture/Level/TutorialLevel/Target/tutorial_target_001.png"));
	}

	// Tutorial_Target_001
	/*{
		{
			mAssetManager->CreateMaterial("Mat_tutorial_target");

			CMaterial* material = mAssetManager->FindMaterial("Mat_tutorial_target");

			material->SetPixelShader("DefaultMaterialShader");
			material->SetSamplerType(ETextureSamplerType::Linear);
			material->AddTexture("Tex_tutorial_target", TEXT("Texture/Level/TutorialLevel/Target/tutorial_target_001.png"), 0);
		}
	}*/

	{
		mAssetManager->LoadTexture("Tex_tutorial_pyramid_topper", TEXT("Texture/Level/TutorialLevel/tutorial_pyramid_topper.png"));
	}

	// Tutorial_Target_001
	/*{
		{
			mAssetManager->CreateMaterial("Mat_tutorial_pyramid_topper");

			CMaterial* material = mAssetManager->FindMaterial("Mat_tutorial_pyramid_topper");

			material->SetPixelShader("DefaultMaterialShader");
			material->SetSamplerType(ETextureSamplerType::Linear);
			material->AddTexture("Tex_tutorial_pyramid_topper", TEXT("Texture/Level/TutorialLevel/tutorial_pyramid_topper.png"), 0);
		}
	}*/

	mColRenderPtr = CreateObj<CTutorialCollisionMap>("pTutorialColMap");
	mColRenderPtr->SetName("TutorialColMap");
	mColRenderPtr->SetWorldPos(0.0f, 100.0f);
	mColRenderPtr->SetZOrder(Engine::Z_Order::Pixel);

	mTutorialMapRenderPtr = CreateObj<CTutorialMap>("pTutorialMap");
	mTutorialMapRenderPtr->SetName("TutorialMap");
	mTutorialMapRenderPtr->SetWorldPos(0.0f, 100.f);
	mTutorialMapRenderPtr->SetZOrder(Engine::Z_Order::Background);
	mTutorialMapRenderPtr->SetWorldPos(0.0f, 100.0f);

	mPlayerRenderPtr = CreateObj<CCupHead>("pCupHead");
	mPlayerRenderPtr->SetName("CupHead");

	mPlayerRenderPtr->SetWorldPos(CCupHeadGameDataBase::DataAcess.FCupHeadTutorialPostion);

	mPlayerRenderPtr->SetZOrder(Engine::Z_Order::Player);

	mCameraRenderPtr = CreateObj<CCameraObject>("pTutorialCamera");
	mCameraRenderPtr->SetName("TutorialCamera");
	mCameraRenderPtr->SetContentCameraType(Client::ECameraType::Field);
	mCameraRenderPtr->SetCameraLayerType(Client::ECameraLayerType::Tutorial);
	mCameraRenderPtr->SetWorldPos(0.0f, 0.0f);
	mCameraRenderPtr->SetZOrder(Engine::Z_Order::Camera);

	// 340.44, 68.24

	mTargetRenderPtr = CreateObj<CTarget>("pTarget");
	mTargetRenderPtr->SetName("Target");
	mTargetRenderPtr->SetWorldPos(352.0f, 50.0f);
	mTargetRenderPtr->SetZOrder(Engine::Z_Order::Object);


	{
		mParryBeadFirstRenderPtr = CreateObj<CParryBeadFirst>("pParryFirst");
		mParryBeadFirstRenderPtr->SetName("ParryFirst");
		mParryBeadFirstRenderPtr->SetWorldPos(703.f, 92.f);

		mParryBeadFirstRenderPtr->SetZOrder(Engine::Z_Order::Object);
	}

	{
		mParryBeadSecondRenderPtr = CreateObj<CParryBeadSecond>("pParrySecond");
		mParryBeadSecondRenderPtr->SetName("ParrySecond");
		mParryBeadSecondRenderPtr->SetWorldPos(894.f, 92.f);

		mParryBeadSecondRenderPtr->SetZOrder(Engine::Z_Order::Object);
	}

	{
		mParryBeadThirdRenderPtr = CreateObj<CParryBeadThird>("pParryThird");
		mParryBeadThirdRenderPtr->SetName("ParryThird");
		mParryBeadThirdRenderPtr->SetWorldPos(1087.f, 92.f);

		mParryBeadThirdRenderPtr->SetZOrder(Engine::Z_Order::Object);

		CParryBase::InitializeBeads();
	}

	{
		mDoorRenderPtr = CreateObj<CDoor>("pColliderDoor");
		mDoorRenderPtr->SetName("pDoor");
		mDoorRenderPtr->SetWorldPos(2753.0f, -140.f);
		mDoorRenderPtr->SetZOrder(Engine::Z_Order::Collider);
	}

	if (mCameraRenderPtr && mPlayerRenderPtr)
	{
		// 1. 카메라의 타겟을 플레이어로 설정
		mCameraRenderPtr->SetTarget(mPlayerRenderPtr);

		//2. 맵의 왼쪽 끝 X좌표, 아래쪽 끝 Y좌표, 오른쪽 끝 X좌표, 위쪽 끝 Y좌표
		mCameraRenderPtr->SetCameraBounds(FVector4D(-2400.f, -500.f, 2400.f, 500.f));
	}

	return TRUE;
}

BOOL Client::CTutorialLevel::Init(const char* FileName)
{
	__super::Init();

	this->SetSceneType(ELevelType::Type::TutorialLevel);

	::SetWindowTextW(g_hWnd, TEXT("Tutorial 씬입니다"));

	return TRUE;
}

HRESULT CTutorialLevel::PreUpdate(FLOAT DeltaTime)
{
	__super::PreUpdate(DeltaTime);

	CCupHead* pDynamicPtr = dynamic_cast<CCupHead*>(mPlayerRenderPtr.Get());

	mCameraRenderPtr->SetBindingPlayerHp(pDynamicPtr->GetPlayerHP());
	mCameraRenderPtr->SetBindingPlayerParryStack(pDynamicPtr->GetPlayerExStack());
	mCameraRenderPtr->SetBindingBulletType(pDynamicPtr->GetBulletType());


#ifdef _DEBUG
	if (mDebug == true)
	{
		mColRenderPtr->SetZOrder(Engine::Z_Order::Collider);
	}
	else
	{
		mColRenderPtr->SetZOrder(Engine::Z_Order::Pixel);
	}
#endif // _DEBUG

	return S_OK;
}

HRESULT CTutorialLevel::Update(FLOAT DeltaTime)
{
	__super::Update(DeltaTime);

	CTutorialLevel::ProcessCSceneChangeCheck();

	return S_OK;
}

//HRESULT CTutorialLevel::PostRender(FLOAT DeltaTime)
//{
//	//__super::PostRender(DeltaTime);
//
//	return S_OK;
//}

HRESULT CTutorialLevel::SceneDebugRender(FLOAT DeltaTime)
{
	__super::SceneDebugRender(DeltaTime);

#ifdef _DEBUG
	ImGui::Begin("TutorialLevelSceneRender");
	ImGui::Checkbox("Render", &mDebug);
	ImGui::End();
#endif // _DEBUG


	return S_OK;
}

void CTutorialLevel::OnFadeOutFinished()
{
	CSceneManager::Get_Instance()->ReserveChangeScene([]()
		{
			return new COverWorldLevel;
		});
}

void CTutorialLevel::ProcessCSceneChangeCheck()
{
	CCupHead* DynamicCCupHeadPtr = dynamic_cast<CCupHead*>(mPlayerRenderPtr.Get());

	if (!DynamicCCupHeadPtr)
	{
		ERR_MSG_BOX("다운 캐스팅 실패!");
	}

	if (!mIsChangingScene && DynamicCCupHeadPtr->GetIsDoorToOverWorld() && DynamicCCupHeadPtr->m_bIsPortal_in_progress == true)
	{
		// 씬 전환 시작 플래그
		mIsChangingScene = true;

		if (mCameraRenderPtr)
		{
			CSceneManager::Get_Instance()->ChangeSceneWithFade<COverWorldLevel>();
		}
		else
		{
			CTutorialLevel::OnFadeOutFinished();
		}
	}
}

bool CTutorialLevel::Tutorial_SoundOn(const bool& _SoundOn)
{
	//ASSET_MGR->GetSoundManager()->SetGroupVolume("BGM", 10);

	if (_SoundOn)
	{
		ASSET_MGR->GetSoundManager()->Play("Tutorial");
	}
	
	return true;
}

void CTutorialLevel::SoundFree()
{
	ASSET_MGR->GetSoundManager()->Stop("Tutorial");
}

void CTutorialLevel::Free()
{
	SoundFree();
}