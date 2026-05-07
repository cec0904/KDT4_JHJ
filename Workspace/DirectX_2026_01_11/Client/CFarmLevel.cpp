#include "pch.h"

#include <Engine/CDevice.h>

#include "CSceneManager.h"

#include "CCameraObject.h"

#include "CFarmLevelCollisionMap.h"

#include "CFarmStageBackMap.h"

#include "CFarmMapDirt.h"

#include "CFarmMapStem.h"

#include "CFarmStageGroundMap.h"

#include "CFarmMapFront.h"

#include "CFarmLevel.h"

#include "CCupHead.h"

#include "CReadyWidget.h"

#include "CKnockOutWidget.h"

#include "CYouDiedWidget.h"

//////Potato///////////
#include "CPotatoBase.h"

#include "COnionBase.h"

#include "COverWorldLevel.h"

#include "CEndingLevel.h"

USINGNAMESPACE(Engine)
USINGNAMESPACE(Client)

CFarmLevel::CFarmLevel()
{
}

CFarmLevel::~CFarmLevel()
{
	CFarmLevel::Free();
}

BOOL CFarmLevel::Init()
{
	CScene::Init();

	this->SetSceneType(ELevelType::Type::FarmLevel);

	::SetWindowTextA(g_hWnd, "FarmLevel 입니다.");

	CFarmLevel::Announcer_End_SoundOn(true);
	CFarmLevel::FarmLevel_Background_SoundOn(true);


	// DebugBox
	{
		mAssetManager->LoadTexture("Tex_BlueBox", TEXT("Texture\\DebugImage\\BlueBox.png"));
	}

	// ColliderMap
	{
		mAssetManager->LoadTexture("Tex_Farm_PixelMap", TEXT("Texture\\Level\\BossFarmLevel\\boss_farm_map_col.png"));
	}

	// Map Ground(A)
	{
		mAssetManager->LoadTexture("Tex_Farm_Back", TEXT("Texture\\Level\\BossFarmLevel\\boss_farm_map_back0.png"));
		
	}

	// Map Ground(B)
	{
		mAssetManager->LoadTexture("Tex_Farm_Dirt", TEXT("Texture\\Level\\BossFarmLevel\\boss_farm_map_back1.png"));
	}

	// Map Ground(B)
	{
		mAssetManager->LoadTexture("Tex_Farm_Stem", TEXT("Texture\\Level\\BossFarmLevel\\boss_farm_map_back3.png"));
	}

	// Map Ground(D)
	{
		mAssetManager->LoadTexture("Tex_Farm_Ground", TEXT("Texture\\Level\\BossFarmLevel\\boss_farm_map_back4.png"));
	}

	// Map Ground(E)
	{
		mAssetManager->LoadTexture("Tex_Farm_Front", TEXT("Texture\\Level\\BossFarmLevel\\boss_farm_map_front.png"));
	}

	// 카메리 오브젝트를 만든다.
	this->mCameraRenderPtr = CreateObj<Client::CCameraObject>("pFarmLevelCameraObject");
	this->mCameraRenderPtr->SetName("pFarmLevelCameraObject");

	this->mCameraRenderPtr->SetCameraLayerType(Client::ECameraLayerType::Parm);

	this->mCameraRenderPtr->SetContentCameraType(Client::ECameraType::Field);

	this->mCameraRenderPtr->SetZOrder(Engine::FarmZorder::CAMERA);

	this->mCollisionRenderPtr = CreateObj<Client::CFarmLevelCollisionMap>("pCFarmCollisionMap");
	this->mCollisionRenderPtr->SetName("pCFarmCollisionMap");
	this->mCollisionRenderPtr->SetZOrder(Engine::FarmZorder::BACKGROUND_FIXEL);


	this->mFarmBackRenderPtr = CreateObj<Client::CFarmStageBackMap>("pFarmBackMap");
	this->mFarmBackRenderPtr->SetName("pFarmBackMap");
	this->mFarmBackRenderPtr->SetWorldPos(0.0f, 0.0f, 0.0f);
	this->mFarmBackRenderPtr->SetZOrder(Engine::FarmZorder::BACKGROUND_A);

	this->mFarmMapDirtRenderPtr = CreateObj<Client::CFarmMapDirt>("pFarmMapDirt");
	this->mFarmMapDirtRenderPtr->SetName("pFarmMapDirt");
	this->mFarmMapDirtRenderPtr->SetWorldPos(0.0f, 0.0f, 0.0f);
	this->mFarmMapDirtRenderPtr->SetZOrder(Engine::FarmZorder::BACKGROUND_B);

	this->mFarmStemRenderPtr = CreateObj<Client::CFarmMapStem>("pFarmSteam");
	this->mFarmStemRenderPtr->SetName("pFarmBackMap");
	this->mFarmStemRenderPtr->SetWorldPos(0.0f, 0.0f, 0.0f);
	this->mFarmStemRenderPtr->SetZOrder(Engine::FarmZorder::BACKGROUND_C);

	this->mFarmStageRenderPtr = CreateObj<Client::CFarmStageGroundMap>("pFarmBackGround");
	this->mFarmStageRenderPtr->SetName("pFarmBackGround");
	this->mFarmStageRenderPtr->SetWorldPos(0.0f, 0.0f, 0.0f);
	this->mFarmStageRenderPtr->SetZOrder(Engine::FarmZorder::BACKGROUND_D);

	this->mPlayerRenderPtr = CreateObj<Client::CCupHead>("pCCupHeadPlayer");
	this->mPlayerRenderPtr->SetName("pCCupHeadPlayer");
	this->mPlayerRenderPtr->SetWorldPos(CCupHeadGameDataBase::DataAcess.FCupHeadFarmLevelPostion);
	this->mPlayerRenderPtr->SetZOrder(Engine::FarmZorder::CUPHEAD);
	this->mPlayerRenderPtr->ReBindingInput();

	this->mPlayerRenderPtr->SetInputPause(true);
	this->mPlayerRenderPtr->SetIntroAnimation(true);

	

	this->mFarmFrontRenderPtr = CreateObj<Client::CFarmMapFront>("pFarmFront");
	this->mFarmFrontRenderPtr->SetName("pFarmFront");
	this->mFarmFrontRenderPtr->SetWorldPos({ 0.0f, 0.0f, 0.0f });
	this->mFarmFrontRenderPtr->SetZOrder(Engine::FarmZorder::BACKGROUND_E);

	

	this->mReadyWidgetRenderPtr = CreateObj<Client::CReadyWidget>("pReadyPtr");
	this->mReadyWidgetRenderPtr->SetName("pReadyPtr");
	this->mReadyWidgetRenderPtr->SetWorldPos({(float)Client::g_iWinSizeX * 0.5f, (float)Client::g_iWinSizeY * 0.5f, 0.0f });
	this->mReadyWidgetRenderPtr->SetZOrder(Engine::FarmZorder::UI);

	this->mKnockOutWidgetRenderPtr = CreateObj<Client::CKnockOutWidget>("pKnockOutPtr");
	this->mKnockOutWidgetRenderPtr->SetName("pKnockOutPtr");
	this->mKnockOutWidgetRenderPtr->SetWorldPos({ (float)Client::g_iWinSizeX * 0.5f, (float)Client::g_iWinSizeY * 0.5f, 0.0f });
	this->mKnockOutWidgetRenderPtr->SetZOrder(Engine::FarmZorder::UI);

	this->mYouDiedWidgetRenderPtr = CreateObj<Client::CYouDiedWidget>("pYouDiedPtr");
	this->mYouDiedWidgetRenderPtr->SetName("pYouDiedPtr");
	this->mYouDiedWidgetRenderPtr->SetWorldPos({ (float)Client::g_iWinSizeX * 0.5f, (float)Client::g_iWinSizeY * 0.5f, 0.0f });
	this->mYouDiedWidgetRenderPtr->SetZOrder(Engine::FarmZorder::UI);

	this->mCPotatoBossRenderPtr = CreateObj<CPotatoBase>("pPotatoBoss");
	this->mCPotatoBossRenderPtr->SetName("pPotatoBoss");
	this->mCPotatoBossRenderPtr->SetWorldPos({ 400.0f, -80.0f, 0.0f });
	this->mCPotatoBossRenderPtr->SetZOrder(Engine::FarmZorder::BOSS_GROUND_BASE);

#pragma region Onion BOSS
	{
		mCOnionBossRenderPtr = CreateObj<CObjectSpawnPoint>("pBoss_Onion");;
		mCOnionBossRenderPtr->SetSpawnType(EObjectSpawnType::Boss_Onion);
		mCOnionBossRenderPtr->SetSpawnLoopType(EObjectSpawnLoopType::Once);
		mCOnionBossRenderPtr->SetSpawnCountType(EObjectSpawnCountType::manual);
		mCOnionBossRenderPtr->SetSpawnConditionalType(EObjectSpawnconditional::POTATO_BOSS_CLEAR);
		mCOnionBossRenderPtr->SetImmediateSpawn(false);
		mCOnionBossRenderPtr->SetSpawnTime(5.f, false);
		mCOnionBossRenderPtr->SetWorldPos(0.f, -100.f);
	}
#pragma endregion

#pragma region Carrot BOSS
	{
		mCCarrotBossRenderPtr = CreateObj<CObjectSpawnPoint>("pBoss_Carrot");;
		mCCarrotBossRenderPtr->SetSpawnType(EObjectSpawnType::Boss_Carrot);
		mCCarrotBossRenderPtr->SetSpawnLoopType(EObjectSpawnLoopType::Once);
		mCCarrotBossRenderPtr->SetSpawnCountType(EObjectSpawnCountType::manual);
		mCCarrotBossRenderPtr->SetSpawnConditionalType(EObjectSpawnconditional::ONION_BOSS_CLEAR);
		mCCarrotBossRenderPtr->SetImmediateSpawn(false);
		mCCarrotBossRenderPtr->SetSpawnTime(5.f, false);
		mCCarrotBossRenderPtr->SetWorldPos(0.f, 30.f);
	}
#pragma endregion

	//467
	//382 
	return TRUE;
}

BOOL CFarmLevel::Init(const char* FileName)
{
	CScene::Init(FileName);

	this->SetSceneType(ELevelType::Type::FarmLevel);

	return TRUE;
}

HRESULT CFarmLevel::Input(FLOAT DeltaTime)
{
	CScene::Input(DeltaTime);

	return S_OK;
}

HRESULT CFarmLevel::PreUpdate(FLOAT DeltaTime)
{
	CScene::PreUpdate(DeltaTime);

	mCameraRenderPtr->SetBindingPlayerHp(mPlayerRenderPtr->GetPlayerHP());
	mCameraRenderPtr->SetBindingPlayerParryStack(mPlayerRenderPtr->GetPlayerExStack());
	mCameraRenderPtr->SetBindingBulletType(mPlayerRenderPtr->GetBulletType());

#ifdef _DEBUG
	if (mDebug == true)
	{
		mCollisionRenderPtr->SetZOrder(Engine::FarmZorder::COLLIDER);
	}
	else
	{
		mCollisionRenderPtr->SetZOrder(Engine::FarmZorder::BACKGROUND_FIXEL);
	}
#endif // _DEBUG

	if (CCupHeadGameDataBase::DataAcess.bIsCarrotClear && 
		CCupHeadGameDataBase::DataAcess.bCFarmLevelClear && 
		CCupHeadGameDataBase::DataAcess.GetClearCount() != 2)
	{
		CSceneManager::Get_Instance()->ChangeSceneWithFade<Client::COverWorldLevel>();

		{
			CCupHeadGameDataBase::DataAcess.FCupHeadOverWorldPostion = CCupHeadGameDataBase::DataAcess.EnterFarmPlayerPos;
		}
	}
	else if (CCupHeadGameDataBase::DataAcess.bIsCarrotClear &&
			CCupHeadGameDataBase::DataAcess.bCFarmLevelClear &&
			CCupHeadGameDataBase::DataAcess.GetClearCount() >= 2)
	{
		{
			CSceneManager::Get_Instance()->ChangeSceneWithFade<Client::CEndingLevel>();
		}
	}

	return S_OK;
}

HRESULT CFarmLevel::Update(FLOAT DeltaTime)
{
	CScene::Update(DeltaTime);

	

	return S_OK;
}

HRESULT CFarmLevel::PostUpdate(FLOAT DeltaTime)
{
	CScene::PostUpdate(DeltaTime);

	return S_OK;
}

HRESULT CFarmLevel::Collision(FLOAT DeltaTime)
{
	CScene::Collision(DeltaTime);

	return S_OK;
}

HRESULT CFarmLevel::Render(FLOAT DeltaTime)
{
	CScene::Render(DeltaTime);

	return S_OK;
}

void CFarmLevel::RenderUI(FLOAT DeltaTime)
{
	CScene::RenderUI(DeltaTime);

}

void CFarmLevel::EndFrame(FLOAT DeltaTime)
{
	CScene::EndFrame(DeltaTime);

}

HRESULT CFarmLevel::SceneDebugRender(FLOAT DeltaTime)
{
	CScene::SceneDebugRender(DeltaTime);

#ifdef _DEBUG
	ImGui::Begin("FarmLevelSceneRender");
	ImGui::Checkbox("Render", &mDebug);
	ImGui::End();
#endif // _DEBUG

	return S_OK;
}

void CFarmLevel::OnFadeOutFinished()
{


}

void CFarmLevel::ProcessCSceneChangeCheck()
{

}

void CFarmLevel::Announcer_End_SoundOn(const bool& _SoundOn)
{
	size_t RandomIndex = CGameEngineRandom::MainRandom.RandomInt(0, 1);

	if (_SoundOn)
	{
		if (0 == RandomIndex)
		{
			ASSET_MGR->GetSoundManager()->PlayOneShot("announcer_End_B");
		}
		else if (1 == RandomIndex)
		{
			ASSET_MGR->GetSoundManager()->PlayOneShot("announcer_End_A");
		}
	}
	
}

void CFarmLevel::SoundFree()
{
	ASSET_MGR->GetSoundManager()->Stop("boss_farm_bgm");
}

void CFarmLevel::Free()
{
	CFarmLevel::SoundFree();
}

void CFarmLevel::FarmLevel_Background_SoundOn(const bool& _SoundOn)
{
	ASSET_MGR->GetSoundManager()->Play("boss_farm_bgm");
}
