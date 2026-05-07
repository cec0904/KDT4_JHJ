#include "pch.h"
#include <Engine/CScene.h>
#include <Engine/CSceneUIManager.h>

#include "CSceneManager.h"

#include "COverWorldColMap.h"
#include "COverWorldMap.h"

#include "COverWorldMap_Brush_Left.h"
#include "COverWorldMap_Brush_Right.h"

#include "CCupHead_OverWorld_Player.h"
#include "CCupHeadHouse.h"
#include "CRibby.h"
#include "CRibbyWave.h"

#include "CLeftTree.h"
#include "CTree_Island.h"
#include "CDock.h"
#include "CBoat.h"
#include "CLightHouse.h"
#include "CBepi.h"
#include "CFarm.h"
#include "CDragonTower.h"

#include "COverWorldFlag.h"

#include "COverWorldLevel.h"
#include "CFarmLevel.h"
#include "CDragonLevel.h"

// UI
#include "CTheRootPack_Dragon.h"
#include "CTheRootPack.h"

#include "CFarmLevel.h"


USINGNAMESPACE(Engine)
USINGNAMESPACE(Client)

Client::COverWorldLevel::COverWorldLevel()
{

}

Client::COverWorldLevel::~COverWorldLevel()
{
	COverWorldLevel::Free();
}

bool COverWorldLevel::OverWorld_SoundOn(const bool& _SoundOn)
{
	if (_SoundOn)
	{
		ASSET_MGR->GetSoundManager()->Play("OverWorld");
	}

	return true;
}

void COverWorldLevel::Sound_Free()
{
	ASSET_MGR->GetSoundManager()->Stop("OverWorld");
}

BOOL Client::COverWorldLevel::Init()
{
	CScene::Init();

	this->SetSceneType(ELevelType::Type::OverWorldLevel);

	::SetWindowTextW(g_hWnd, TEXT("OverWorld 씬입니다"));

	if (m_bIsOverWorldSoundbool == false)
	{
		m_bIsOverWorldSoundbool = true;
		OverWorld_SoundOn(true);
	}

	// DebugBox
	{
		mAssetManager->LoadTexture("Tex_BlueBox", TEXT("Texture\\DebugImage\\BlueBox.png"));
	}

	// OverWorldMap
	{
		mAssetManager->LoadTexture("Tex_Overworld_Map", TEXT("Texture\\Level\\Overworld\\Overworld_Map.png"));
		//mAssetManager->LoadTexture("Tex_Overworld_Map", TEXT("Texture\\Level\\Overworld\\Background\\WorldMap_Background.png"));
	}

	// OverWorldColMap
	{
		mAssetManager->LoadTexture("Tex_OverWorld_ColMap", TEXT("Texture\\Level\\Overworld\\Overworld_ColMap.png"));
		//mAssetManager->LoadTexture("Tex_OverWorld_ColMap", TEXT("Texture\\Level\\Overworld\\Overworld_ColMap.png"));
	}

	// OverWorldLeftBush
	{
		//mAssetManager->LoadTexture("Tex_OverWorld_LeftBush", TEXT("Texture\\Level\\Overworld\\Upper\\Background\\Overworld_Bush_Left.png"));
		mAssetManager->LoadTexture("Tex_OverWorld_LeftBush", TEXT("Texture\\Level\\Overworld\\Background\\WorldMap_BackgroundTrees_01.png"));
	}

	// OverWorldLeftTree
	{
		mAssetManager->LoadTexture("Tex_OverWorld_LeftTree", TEXT("Texture\\Level\\Overworld\\Background\\WorldMap_BackgroundTrees_02.png"));
	}
		

	// OverWorldRightBush
	{
		mAssetManager->LoadTexture("Tex_OverWorld_RightBush", TEXT("Texture\\Level\\Overworld\\Upper\\Bush\\Overworld_Bush_Right.png"));
	}

	// OverWorldTree_IsLand
	{
		mAssetManager->LoadTexture("Tex_Tree_Island", TEXT("Texture\\Level\\Overworld\\Upper\\1.Left\\Tree_Island.png"));
	}

	// OverWorld_CDock
	{
		mAssetManager->LoadTexture("Tex_CDock", TEXT("Texture\\Level\\Overworld\\Upper\\0.Small_Island\\Dock&Boat\\Dock.png"));
	}

	// OverWorld_CBoat
	{
		mAssetManager->LoadTexture("Tex_CBoat", TEXT("Texture\\Level\\Overworld\\Upper\\0.Small_Island\\Dock&Boat\\Boat.png"));
	}

	// OverWorld_LightHouse
	{
		mAssetManager->LoadTexture("Tex_CLightHouse", TEXT("Texture\\Level\\Overworld\\Upper\\0.Small_Island\\Lighthouse&Bouy\\Lighthouse.png"));
	}

	// OverWorld_LightHouse
	{
		mAssetManager->LoadTexture("Tex_ZWidget", TEXT("Texture\\Level\\Overworld\\overworld_zbutton.png"));
	}


	// Camera
	{
		mCameraRenderPtr = CreateObj<Client::CCameraObject>("pOverWorldCamera");
		mCameraRenderPtr->SetName("pOverWorldCamera");

		mCameraRenderPtr->SetContentCameraType(Client::ECameraType::Overworld);

		mCameraRenderPtr->SetCameraLayerType(Client::ECameraLayerType::Nomal);

		mCameraRenderPtr->SetZOrder(Engine::Z_Order::Camera);
	}

	// CreateOverWorldColMap
	{
		mOverWorldColMapRenderPtr = CreateObj <Client::COverWorldColMap>("pOverWorldColMap");
		mOverWorldColMapRenderPtr->SetName("pOverWorldPixelColMap");

		mOverWorldColMapRenderPtr->SetZOrder(Engine::Z_Order::Pixel);
	}


	// CreateOverWorldMap
	{
		mOverWorldMapRenderPtr = CreateObj<Client::COverWorldMap>("pOverWorldMap");
		mOverWorldMapRenderPtr->SetName("pOverWorldMap");

		mOverWorldMapRenderPtr->SetZOrder(Engine::Z_Order::Background);
	}

	// CreateHouse
	{
		mCCupHeadHouseRenderPtr = CreateObj<Client::CCupHeadHouse>("pOverWorldHouse");
		mCCupHeadHouseRenderPtr->SetName("pOverWorldHouse");

		mCCupHeadHouseRenderPtr->SetZOrder(Engine::Z_Order::Object);

		mCCupHeadHouseRenderPtr->SetWorldPos(-1230.f, 400.f);
	}

	// CreateLeftBush
	{
		mOverWorldMapLeft_BrushRenderPtr = CreateObj<Client::COverWorldMap_Brush_Left>("pOverWorldLeftBush");
		mOverWorldMapLeft_BrushRenderPtr->SetName("pOverWorldLeftBush");

		mOverWorldMapLeft_BrushRenderPtr->SetZOrder(Engine::Z_Order::BackgrountFrontLeftBrush);

		mOverWorldMapLeft_BrushRenderPtr->SetWorldPos(-1155.0f, 162.0f);
	}

	// CreateLeftTree
	{
		mOverWorldMapLeft_TreeRenderPtr = CreateObj<Client::CLeftTree>("pOverWorldLeftTree");
		mOverWorldMapLeft_TreeRenderPtr->SetName("pOverWorldLeftTree");

		mOverWorldMapLeft_TreeRenderPtr->SetZOrder(Engine::Z_Order::BackgrountFrontLeftBrush);

		mOverWorldMapLeft_TreeRenderPtr->SetWorldPos(-113.0f, 430.0f);
	}

	// CreateRightBush
	{
		mOverWorldMapRight_BrushRenderPtr = CreateObj<Client::COverWorldMap_Brush_Right>("pOverWorldRightBush");
		mOverWorldMapRight_BrushRenderPtr->SetName("pOverWorldRightBush");

		mOverWorldMapRight_BrushRenderPtr->SetZOrder(Engine::Z_Order::BackgrountFrontRightBrush);

		mOverWorldMapRight_BrushRenderPtr->SetWorldPos(930.0f, 45.0f);
	}


	// CreateRibby
	{
		mCCRibbyRenderPtr = CreateObj<Client::CRibby>("pOverWorldCRibby");
		mCCRibbyRenderPtr->SetName("pOverWorldCRibby");
		mCCRibbyRenderPtr->SetZOrder(Engine::Z_Order::BackgrountFrontRightBrush);
		mCCRibbyRenderPtr->SetWorldPos(200.0f, -780.f);
	}

	// CreateRibbyWave
	{
		mCCRibbyWaveRenderPtr = CreateObj<Client::CRibbyWave>("pOverWorldCRibbyWave");
		mCCRibbyWaveRenderPtr->SetName("pOverWorldCRibbyWave");

		mCCRibbyWaveRenderPtr->SetZOrder(Engine::Z_Order::BackgrountFrontRightBrush);

		mCCRibbyWaveRenderPtr->SetWorldPos(180.0f, -900.f);
	}

	// Create_CTree_Island
	{
		mCTree_IslandRenderPtr = CreateObj<Client::CTree_Island>("pCTree_Island");
		mCTree_IslandRenderPtr->SetName("pCTree_Island");

		mCTree_IslandRenderPtr->SetZOrder(Engine::Z_Order::Tree);

		mCTree_IslandRenderPtr->SetWorldPos(425.0f, -850.f);
	}

	//Create CDock
	{
		mCDock_RenderPtr = CreateObj<Client::CDock>("pCDock");
		mCDock_RenderPtr->SetName("pCDock");

		mCDock_RenderPtr->SetZOrder(Engine::Z_Order::Tree);

		mCDock_RenderPtr->SetWorldPos(-1435.0f, -200.0f);
	}

	//Create CBoat
	{
		mCBoat_RenderPtr = CreateObj<Client::CBoat>("pCBoat");
		mCBoat_RenderPtr->SetName("pCBoat");

		mCBoat_RenderPtr->SetZOrder(Engine::Z_Order::Tree);

		mCBoat_RenderPtr->SetWorldPos(-1570.0f, -200.0f);
	}

	//Create CLightHouse
	{
		mCLightHouse_RenderPtr = CreateObj<Client::CLightHouse>("pCLightHouse");
		mCLightHouse_RenderPtr->SetName("pCLightHouse");

		mCLightHouse_RenderPtr->SetZOrder(Engine::Z_Order::BackgrountFrontRightBrush);

		mCLightHouse_RenderPtr->SetWorldPos(-1800.0f, 490.0f);
	}

	// Create Bepi
	{
		mCBepiRenderPtr = CreateObj<Client::CBepi>("pCBepi");
		mCBepiRenderPtr->SetName("pCBepi");

		mCBepiRenderPtr->SetZOrder(Engine::Z_Order::Object);

		mCBepiRenderPtr->SetWorldPos(1284.0f, -467.0f);
	}

	// Create CFarm
	{
		mCFarmRenderPtr = CreateObj<Client::CFarm>("pFarm");
		mCFarmRenderPtr->SetName("pFarm");

		mCFarmRenderPtr->SetZOrder(Engine::Z_Order::ActiveObjet);

		mCFarmRenderPtr->SetWorldPos(-120.38f, -380.22f);
	}

	{
		mCDragonTowerRenderPtr = CreateObj<Client::CDragonTower>("pDragonTower");
		mCDragonTowerRenderPtr->SetName("pDragonTower");

		mCDragonTowerRenderPtr->SetZOrder(Engine::Z_Order::ActiveObjet);

		mCDragonTowerRenderPtr->SetWorldPos({ 1309.85f, 799.10f });
	}

	// Create The Root Pack Farm
	{
		this->mTheRootPackRenderPtr = CreateObj<Client::CTheRootPack>("pTheRootPack");
		this->mTheRootPackRenderPtr->SetName("pTheRootPack");
		this->mTheRootPackRenderPtr->SetWorldPos({ (float)Client::g_iWinSizeX * 0.5f, (float)Client::g_iWinSizeY * 0.5f, 0.0f });
		this->mTheRootPackRenderPtr->SetZOrder(Engine::FarmZorder::UI);
	}

	// Create The Root Pack Dragon
	{
		this->mTheRootPackDragonRenderPtr = CreateObj<Client::CTheRootPack_Dragon>("pTheRootPack_Dragon");
		this->mTheRootPackDragonRenderPtr->SetName("pTheRootPack_Dragon");
		this->mTheRootPackDragonRenderPtr->SetWorldPos({ (float)Client::g_iWinSizeX * 0.5f, (float)Client::g_iWinSizeY * 0.5f, 0.0f });
		this->mTheRootPackDragonRenderPtr->SetZOrder(Engine::FarmZorder::UI);
	}

	// -1191.21 , 290.29(좌표값)
	// OverWorldPlayer
	{
		mPlayerRenderPtr = CreateObj<Client::CCupHead_OverWorld_Player>("pOverWorldPlayer");
		mPlayerRenderPtr->SetName("pOverWorldPlayer");
		mPlayerRenderPtr->SetZOrder(Engine::Z_Order::Player);
		mPlayerRenderPtr->SetWorldPos(CCupHeadGameDataBase::DataAcess.FCupHeadOverWorldPostion);

		// 생성 직후 입력 바인딩 및 그룹 상태를 확실하게 재설정
		mPlayerRenderPtr->ReBindingInput();
	}

	// OverWorldFlag_For_Farm
	{
		mFarmLevelClearCOverWorldFlag_RenderPtr = CreateObj<Client::COverWorldFlag>("pFarmLevelOverWorldFlag");
		mFarmLevelClearCOverWorldFlag_RenderPtr->SetName("pFarmLevelOverWorldFlag");
		mFarmLevelClearCOverWorldFlag_RenderPtr->SetZOrder(Engine::Z_Order::FLAG);
		mFarmLevelClearCOverWorldFlag_RenderPtr->SetWorldPos(-40.38f, -380.22f);
		mFarmLevelClearCOverWorldFlag_RenderPtr->SetEnable(false);
	}

	// OverWorldFlag_For_Dragon
	{
		mDragonLevelClearCOverWorldFlag_RenderPtr = CreateObj<Client::COverWorldFlag>("pDragonLevelOverWorldFlag");
		mDragonLevelClearCOverWorldFlag_RenderPtr->SetName("pDragonLevelOverWorldFlag");
		mDragonLevelClearCOverWorldFlag_RenderPtr->SetZOrder(Engine::Z_Order::FLAG);
		mDragonLevelClearCOverWorldFlag_RenderPtr->SetWorldPos({ 1450.85f, 799.10f });
		mDragonLevelClearCOverWorldFlag_RenderPtr->SetEnable(false);
	}

	/*{
		* // Temp
		mPlayerRenderPtr = CreateObj<Client::CPlayerObject>("pOverWorldPlayer");
		mPlayerRenderPtr->SetName("pOverWorldPlayer");
		mPlayerRenderPtr->SetZOrder(Engine::Z_Order::Player);
		mPlayerRenderPtr->SetWorldPos(-1191.21f, 290.29f);
	}*/

	// 타겟 설정
	{
		if (mCameraRenderPtr && mPlayerRenderPtr)
		{
			// 1. 카메라의 타겟을 플레이어로 설정
			mCameraRenderPtr->SetTarget((CSceneObject*)mPlayerRenderPtr);

			//2. 맵의 왼쪽 끝 X좌표, 아래쪽 끝 Y좌표, 오른쪽 끝 X좌표, 위쪽 끝 Y좌표
			mCameraRenderPtr->SetCameraBounds(FVector4D(-1360.f, -750.f, 1360.f, 750.f));
		}
	}

	return TRUE;
}

BOOL Client::COverWorldLevel::Init(const char* FileName)
{
	CScene::Init(FileName);

	this->SetSceneType(ELevelType::Type::OverWorldLevel);

	return TRUE;
}

HRESULT Client::COverWorldLevel::Input(FLOAT DeltaTime)
{
	CScene::Input(DeltaTime);

	return S_OK;
}

HRESULT Client::COverWorldLevel::PreUpdate(FLOAT DeltaTime)
{
	CScene::PreUpdate(DeltaTime);

	if (CCupHeadGameDataBase::DataAcess.bCFarmLevelClear == true)
	{
		mFarmLevelClearCOverWorldFlag_RenderPtr->SetEnable(true);
	}
	else if (CCupHeadGameDataBase::DataAcess.bCDragonLevelClear == true)
	{
		mDragonLevelClearCOverWorldFlag_RenderPtr->SetEnable(true);
	}

	if (mCFarmRenderPtr->GetIsPopUpActive())
	{
		mTheRootPackRenderPtr->RenderUIEnable(true);
	}
	else
	{
		mTheRootPackRenderPtr->RenderUIEnable(false);
	}

	if (mCDragonTowerRenderPtr->GetIsPopUpActive())
	{
		mTheRootPackDragonRenderPtr->RenderUIEnable(true);
	}
	else
	{
		mTheRootPackDragonRenderPtr->RenderUIEnable(false);
	}

#ifdef _DEBUG
	if (mDebug == true)
	{
		mOverWorldColMapRenderPtr->SetZOrder(Engine::Z_Order::Collider);
	}
	else
	{
		mOverWorldColMapRenderPtr->SetZOrder(Engine::Z_Order::Pixel);
	}
#endif // _DEBUG

	COverWorldLevel::ProcessCSceneChangeCheck();

	return S_OK;
}

HRESULT Client::COverWorldLevel::Update(FLOAT DeltaTime)
{
	CScene::Update(DeltaTime);

	return S_OK;
}

HRESULT Client::COverWorldLevel::PostUpdate(FLOAT DeltaTime)
{
	CScene::PostUpdate(DeltaTime);

	return S_OK;
}

HRESULT Client::COverWorldLevel::Collision(FLOAT DeltaTime)
{
	CScene::Collision(DeltaTime);

	return S_OK;
}

HRESULT Client::COverWorldLevel::Render(FLOAT DeltaTime)
{
	CScene::Render(DeltaTime);

	return S_OK;
}

void Client::COverWorldLevel::RenderUI(FLOAT DeltaTime)
{
	CScene::RenderUI(DeltaTime);

}

void Client::COverWorldLevel::EndFrame(FLOAT DeltaTime)
{
	CScene::EndFrame(DeltaTime);

}

HRESULT COverWorldLevel::SceneDebugRender(FLOAT DeltaTime)
{
	CScene::SceneDebugRender(DeltaTime);

#ifdef _DEBUG
	ImGui::Begin("OverWorldLevelSceneRender");
	ImGui::Checkbox("Render", &mDebug);
	ImGui::End();
#endif // _DEBUG

	return S_OK;
}

void COverWorldLevel::Free()
{
	COverWorldLevel::Sound_Free();
}

void COverWorldLevel::OnFadeOutFinished()
{
	if (CCupHeadGameDataBase::DataAcess.bCFarmLevelClear == false)
	{
		CSceneManager::Get_Instance()->ReserveChangeScene([]()
			{
				return new CFarmLevel;
			});
	}

	if (CCupHeadGameDataBase::DataAcess.bCDragonLevelClear == false)
	{
		CSceneManager::Get_Instance()->ReserveChangeScene([]()
			{
				return new CDragonLevel;
			});
	}
}

void COverWorldLevel::ProcessCSceneChangeCheck()
{
	if (!mIsChangingScene && mCFarmRenderPtr->GetWillChangeScene())
	{
		// 씬 전환 시작 플래그
		mIsChangingScene = true;

		if (mCameraRenderPtr)
		{
			// 플레이어의 들어갈 때 위치 정보를 받아온다.
			if (CCupHeadGameDataBase::DataAcess.bCFarmLevelClear == false)
			{
				CCupHeadGameDataBase::DataAcess.EnterFarmPlayerPos = mPlayerRenderPtr->GetWorldPosition();
			}
			
			//COverWorldLevel::StartLevelSoundOn(true);

			// 여기다가?
			CSceneManager::Get_Instance()->ChangeSceneWithFade<CFarmLevel>();
		}
		else
		{
			COverWorldLevel::OnFadeOutFinished();
		}		
	}

	mIsChangingScene = false;

	if (!mIsChangingScene && mCDragonTowerRenderPtr->GetWillChangeScene())
	{
		// 씬 전환 시작 플래그
		mIsChangingScene = true;

		if (mCameraRenderPtr)
		{
			// 플레이어의 들어갈 때 위치 정보를 받아온다.
			if (CCupHeadGameDataBase::DataAcess.bCDragonLevelClear == false)
			{
				CCupHeadGameDataBase::DataAcess.EnterDragonPlayerPos = mPlayerRenderPtr->GetWorldPosition();
			}

			

			CSceneManager::Get_Instance()->ChangeSceneWithFade<CDragonLevel>();
		}
		else
		{
			COverWorldLevel::OnFadeOutFinished();
		}

		mIsChangingScene = false;
	}
}

void COverWorldLevel::StartLevelSoundOn(const bool SoundOn)
{
	
}


