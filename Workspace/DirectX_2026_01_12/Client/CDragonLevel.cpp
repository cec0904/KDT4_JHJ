#include "pch.h"
#include <Engine/CDevice.h>
#include <Engine/CGameEngineRandom.h>
#include <random> 

#include "CDragonLevelCollisionMap.h"
#include "CCupHead.h"
#include "CBossDragonMap.h"
#include "CDragonBasePhase1.h"
#include "CDragonBasePhase2.h"
#include "CCloudPlatform.h"

#include "CReadyWidget.h"
#include "CKnockOutWidget.h"
#include "CYouDiedWidget.h"

#include "CSceneManager.h"
#include "CEndingLevel.h"
#include "COverWorldLevel.h"
#include "CDragonLevel.h"

CDragonLevel::CDragonLevel()
{

}

CDragonLevel::~CDragonLevel()
{
	CDragonLevel::Free();
}

BOOL CDragonLevel::Init()
{
	CScene::Init();

	this->SetSceneType(ELevelType::Type::DragonLevel);

	::SetWindowTextA(g_hWnd, "DragonLevel 입니다.");

	CDragonLevel::Announcer_End_SoundOn(true);
	CDragonLevel::DragonLevel_Background_SoundOn(true);

	this->mCameraRenderPtr = CreateObj<CCameraObject>("pDragonLevelCameraObject");
	this->mCameraRenderPtr->SetName("pDragonLevelCameraObject");
	this->mCameraRenderPtr->SetCameraLayerType(Client::ECameraLayerType::Dragon);
	this->mCameraRenderPtr->SetContentCameraType(Client::ECameraType::Field);
	this->mCameraRenderPtr->SetZOrder(Engine::DragonZorder::CAMERA);

	this->mPlayerRenderPtr = CreateObj<Client::CCupHead>("pPlayer");
	this->mPlayerRenderPtr->SetZOrder(Engine::DragonZorder::Player);
	this->mPlayerRenderPtr->ReBindingInput();

	this->mPlayerRenderPtr->SetInputPause(true);
	this->mPlayerRenderPtr->SetIntroAnimation(true);

	this->mCollisionRenderPtr = CreateObj<Client::CDragonLevelCollisionMap>("pDragonColMap");
	this->mCollisionRenderPtr->SetName("pDragonColMap");
	this->mCollisionRenderPtr->SetWorldPos(0.0f, 0.0f, 0.0f);
	this->mCollisionRenderPtr->SetZOrder(Engine::DragonZorder::BACKGUOUND_COLMAP);



	// 드래곤 맵에서는 점프를 좀 더 업 해야함..
	this->mPlayerRenderPtr->SetJumpPower(CCupHeadGameDataBase::DataAcess.DRAGON_LEVEL_JUMP_POWER);

	// 드래곤 레벨에서는 화면 밖으로 떨어지면 죽음(Y축 기준)
	this->mPlayerRenderPtr->SetKillPlayerOnFallBelowY(true);
	this->mPlayerRenderPtr->SetKillOutOfScreenX(true);

	this->mBossDragonMapRenderPtr = CreateObj<Client::CBossDragonMap>("pDragonMap");
	this->mBossDragonMapRenderPtr->SetName("pDragonMap");
	this->mBossDragonMapRenderPtr->SetZOrder(Engine::DragonZorder::BACKGROUND_SKY);

	this->mReadyWidgetRenderPtr = CreateObj<CReadyWidget>("pReadyPtr");
	this->mReadyWidgetRenderPtr->SetName("pReadyPtr");
	this->mReadyWidgetRenderPtr->SetWorldPos({ (float)Client::g_iWinSizeX * 0.5f, (float)Client::g_iWinSizeY * 0.5f, 0.0f });
	this->mReadyWidgetRenderPtr->SetZOrder(Engine::DragonZorder::UI);

	this->mKnockOutWidgetRenderPtr = CreateObj<Client::CKnockOutWidget>("pKnockOutPtr");
	this->mKnockOutWidgetRenderPtr->SetName("pKnockOutPtr");
	this->mKnockOutWidgetRenderPtr->SetWorldPos({ (float)Client::g_iWinSizeX * 0.5f, (float)Client::g_iWinSizeY * 0.5f, 0.0f });
	this->mKnockOutWidgetRenderPtr->SetZOrder(Engine::DragonZorder::UI);

	this->mYouDiedWidgetRenderPtr = CreateObj<Client::CYouDiedWidget>("pYouDiedPtr");
	this->mYouDiedWidgetRenderPtr->SetName("pYouDiedPtr");
	this->mYouDiedWidgetRenderPtr->SetWorldPos({ (float)Client::g_iWinSizeX * 0.5f, (float)Client::g_iWinSizeY * 0.5f, 0.0f });
	this->mYouDiedWidgetRenderPtr->SetZOrder(Engine::FarmZorder::UI);

	this->mDragonPhase1 = CreateObj<Client::CDragonBasePhase1>("pDragon1");
	this->mDragonPhase1->SetName("pDragon1");
	this->mDragonPhase1->SetZOrder(Engine::DragonZorder::Dragon);
	this->mDragonPhase1->SetWorldPos({ 500.0f, -100.0f });

	this->mDragonPhase2 = CreateObj<Client::CDragonBasePhase2>("pDragon2");
	this->mDragonPhase2->SetName("pDragon2");
	this->mDragonPhase2->SetZOrder(Engine::DragonZorder::Dragon);
	this->mDragonPhase2->SetEnable(false);
	this->mDragonPhase2->SetWorldPos({ 1000.0f, 0.0f });

	CDragonLevel::SpawnInitialClouds();

	//this->mPlayerRenderPtr->SetWorldPos({ mCloudYPositions[0].x, mCloudYPositions[0].y + CCupHeadGameDataBase::DataAcess.FCupHeadDragonLevelPostion });
	CDragonLevel::SetPlayerOnStartCloud();

	CDragonLevel::CreateCloudSpawner();

	return TRUE;
}

BOOL CDragonLevel::Init(const char* FileName)
{
	CScene::Init(FileName);

	this->SetSceneType(ELevelType::Type::DragonLevel);

	return TRUE;
}

HRESULT CDragonLevel::Input(FLOAT DeltaTime)
{
	CScene::Input(DeltaTime);
	return S_OK;
}

HRESULT CDragonLevel::PreUpdate(FLOAT DeltaTime)
{
	CScene::PreUpdate(DeltaTime);

	mCameraRenderPtr->SetBindingPlayerHp(mPlayerRenderPtr->GetPlayerHP());
	mCameraRenderPtr->SetBindingPlayerParryStack(mPlayerRenderPtr->GetPlayerExStack());
	mCameraRenderPtr->SetBindingBulletType(mPlayerRenderPtr->GetBulletType());

#ifdef _DEBUG
	if (mDebug == true)
	{
		mCollisionRenderPtr->SetZOrder(Engine::DragonZorder::Debug);
	}
	else
	{
		mCollisionRenderPtr->SetZOrder(Engine::DragonZorder::BACKGUOUND_COLMAP);
	}
#endif // _DEBUG

	if (mPlayerRenderPtr->GetIntroAnimation() == false && !mCloudMovementStarted)
	{
		mCloudMovementStarted = true;

		// 모든 초기 구름들을 움직이기 시작
		for (auto& cloud : mInitialClouds)
		{
			if (cloud)
			{
				cloud->mIsMoving = true;
			}
		}
	}

	if (CCupHeadGameDataBase::DataAcess.bCDragonPhase2Clear &&
		CCupHeadGameDataBase::DataAcess.bCDragonLevelClear &&
		CCupHeadGameDataBase::DataAcess.iClearCount != 2)
	{
		CSceneManager::Get_Instance()->ChangeSceneWithFade<Client::COverWorldLevel>();

		
		CCupHeadGameDataBase::DataAcess.FCupHeadOverWorldPostion = CCupHeadGameDataBase::DataAcess.EnterDragonPlayerPos;
		
	}
	else if (CCupHeadGameDataBase::DataAcess.bCDragonPhase2Clear &&
			 CCupHeadGameDataBase::DataAcess.bCDragonLevelClear &&
			 CCupHeadGameDataBase::DataAcess.iClearCount >= 2)
	{
		CSceneManager::Get_Instance()->ChangeSceneWithFade<Client::CEndingLevel>();
	}

	return S_OK;
}

HRESULT CDragonLevel::Update(FLOAT DeltaTime)
{
	CScene::Update(DeltaTime);

	// [수정] 불필요한 타이머 로직 제거 및 클리어 체크 단순화
	if (CCupHeadGameDataBase::DataAcess.bCDragonPhase2Clear)
	{
		// 1. 모든 구름 정지
		for (auto& cloud : mAllClouds)
		{
			if (cloud)
			{
				cloud->mIsMoving = false;
			}
		}

		// 2. 스포너가 있다면 파괴하여 더 이상 생성되지 않게 함
		if (mCloudSpawner)
		{
			mCloudSpawner->Destroy();
			mCloudSpawner = nullptr;
		}
	}

	if (mDragonPhase1->IsEnable() == TRUE)
	{
		if (mDragonPhase1->IsRunAwayFinished())
		{
			if (mDragonPhase2 != nullptr)
			{
				mDragonPhase2->SetEnable(true);
				mDragonPhase2->SetState("Dash");
				mDragonPhase1->SetEnable(false);
			}
		}
	}

	// ==========================================
	// [화면 밖 구름 정리 로직]
	// ==========================================
	auto it = mAllClouds.begin();
	while (it != mAllClouds.end())
	{
		CCloudPlatform* cloud = *it;

		// 방어 코드: 혹시 null이거나 이미 죽은 객체라면 리스트에서 제거
		if (!cloud || !cloud->IsActive())
		{
			it = mAllClouds.erase(it);
			continue;
		}

		// 구름의 현재 위치 가져오기
		Engine::FVector3D pos = cloud->GetWorldPosition();

		// 화면 왼쪽 끝(예: -1000)을 벗어났는지 확인
		// (해상도나 구름 크기에 따라 적절한 값으로 조정하세요)
		if (pos.x < -900.0f)
		{
			// 1. 엔진에게 오브젝트 파괴 요청 (씬에서 제거됨)
			cloud->Destroy();

			// 2. 관리 리스트(Vector)에서 제거하고 반복자 갱신
			it = mAllClouds.erase(it);
		}
		else
		{
			// 화면 안에 있으면 다음으로 넘어감
			++it;
		}
	}

	return S_OK;
}

HRESULT CDragonLevel::PostUpdate(FLOAT DeltaTime)
{
	CScene::PostUpdate(DeltaTime);
	return S_OK;
}

HRESULT CDragonLevel::Collision(FLOAT DeltaTime)
{
	CScene::Collision(DeltaTime);
	return S_OK;
}

HRESULT CDragonLevel::Render(FLOAT DeltaTime)
{
	CScene::Render(DeltaTime);
	return S_OK;
}

void CDragonLevel::RenderUI(FLOAT DeltaTime)
{
	CScene::RenderUI(DeltaTime);
}

void CDragonLevel::EndFrame(FLOAT DeltaTime)
{
	CScene::EndFrame(DeltaTime);
}

HRESULT CDragonLevel::SceneDebugRender(FLOAT DeltaTime)
{
	CScene::SceneDebugRender(DeltaTime);
#if defined(_DEBUG)
	ImGui::Begin("Cloud Platforms Debug");

	// FindObjectsFromType 대신 관리 중인 벡터(mAllClouds)를 직접 사용
	ImGui::Text("Total Clouds: %d", (int)mAllClouds.size());
	ImGui::Separator();

	static bool allDebugPixel = false;
	static float allOpacity = 1.0f;

	if (ImGui::Button("Toggle All Debug Pixel"))
	{
		allDebugPixel = !allDebugPixel;
		for (auto& cloud : mAllClouds)
		{
			if (cloud)
			{
				cloud->SetDebugPixel(allDebugPixel);
				cloud->mDebug = allDebugPixel;
			}
		}
	}
	ImGui::SameLine();
	ImGui::Text("All Debug: %s", allDebugPixel ? "ON" : "OFF");

	if (ImGui::SliderFloat("All Opacity", &allOpacity, 0.0f, 1.0f))
	{
		for (auto& cloud : mAllClouds)
		{
			if (cloud)
			{
				cloud->SetOpacity(allOpacity);
			}
		}
	}

	ImGui::Separator();

	int cloudIndex = 0;
	for (auto& cloud : mAllClouds)
	{
		if (!cloud) continue;

		ImGui::PushID(cloudIndex);
		ImGui::Text("Cloud [%d]:", cloudIndex);
		ImGui::Indent();

		Engine::FVector3D pos = cloud->GetWorldPosition();
		ImGui::Text("Position: (%.1f, %.1f)", pos.x, pos.y);
		ImGui::Text("Velocity: (%.1f, %.1f)", cloud->mVelocity.x, cloud->mVelocity.y);
		ImGui::Text("Is Moving: %s", cloud->mIsMoving ? "Yes" : "No");

		bool debugPixel = cloud->mDebug;
		if (ImGui::Checkbox("Debug Pixel Collider", &debugPixel))
		{
			cloud->SetDebugPixel(debugPixel);
			cloud->mDebug = debugPixel;
		}

		float opacity = cloud->GetOpacity();
		if (ImGui::SliderFloat("Opacity", &opacity, 0.0f, 1.0f))
		{
			cloud->SetOpacity(opacity);
		}

		ImGui::Unindent();
		ImGui::Separator();
		ImGui::PopID();
		cloudIndex++;
	}

	ImGui::End();
#endif

#ifdef _DEBUG
	if (mDragonPhase1)
	{
		ImGui::Begin("DragonPhase1 Info##LevelDebug");
		ImGui::Text("x : %.2f y : %.2f",
			(float)mDragonPhase1->GetWorldPosition().x,
			(float)mDragonPhase1->GetWorldPosition().y);
		ImGui::End();
	}
#endif // _DEBUG

#ifdef _DEBUG
	if (mDragonPhase2)
	{
		ImGui::Begin("DragonPhase2 Info##LevelDebug");
		ImGui::Text("x : %.2f y : %.2f",
			(float)mDragonPhase2->GetWorldPosition().x,
			(float)mDragonPhase2->GetWorldPosition().y);
		ImGui::End();
	}
#endif // _DEBUG

#ifdef _DEBUG
	ImGui::Begin("DragonLevelSceneRender");
	ImGui::Checkbox("Render", &mDebug);
	ImGui::End();
#endif // _DEBUG

	return S_OK;
}

void CDragonLevel::OnFadeOutFinished()
{

}

void CDragonLevel::ProcessCSceneChangeCheck()
{

}

void Client::CDragonLevel::SpawnInitialClouds()
{
	// 초기 배치 좌표들
	mCloudYPositions =
	{
		{ -450.0f, -225.0f, 0.0f },
		{ -450.0f, 275.0f, 0.0f },
		{ -250.0f, 50.0f, 0.0f },
		{ -150.0f, -275.0f, 0.0f },
		{ 0.0f, 225.0f, 0.0f },
		{ 100.0f, -170.0f, 0.0f },
		{ 250.0f, 25.0f, 0.0f },
		{ 400.0f, 90.0f, 0.0f }
	};

	// 초기 구름들 직접 배치
	for (const auto& pos : mCloudYPositions)
	{
		auto cloud = CreateObj<CCloudPlatform>("CloudPlatform");
		cloud->SetWorldPos(pos);
		cloud->SetZOrder(Engine::DragonZorder::Clound);

		// 초기에는 정지 상태
		cloud->mIsMoving = false;
		cloud->mVelocity = { CCupHeadGameDataBase::DataAcess.CLOUD_MOVE_SPEED, 0.0f, 0.0f };

		mInitialClouds.push_back(cloud);

		mAllClouds.push_back(cloud);
	}

	// 초기에 배치가 끝나면, 마지막 그리고 그 전 마지막 구름 플랫폼의 좌표를 기억
	if (mCloudYPositions.size() >= 2)
	{
		size_t lastIndex = mCloudYPositions.size() - 1;
		mSecondLastCloudY = mCloudYPositions[lastIndex - 1].y; // 25.0f
		mLastCloudY = mCloudYPositions[lastIndex].y;           // 90.0f
	}
}

void Client::CDragonLevel::CreateCloudSpawner()
{
	mCloudSpawner = CreateObj<Engine::CObjectSpawnPoint>("CloudSpawner");

	float firstSpawnY = GetNextCloudY();

	// CCupHeadDatabase의 값 사용하여 간격 계산
	float fixedInterval = abs(CCupHeadGameDataBase::DataAcess.CLOUD_MOVE_SPEED * CCupHeadGameDataBase::DataAcess.CLOUD_SPAWN_INTERVAL);

	// 마지막 초기 구름 X + 간격
	float spawnX = mCloudYPositions.back().x + fixedInterval;

	mCloudSpawner->SetWorldPos({ spawnX, firstSpawnY, 0.0f });

	// 초기값 갱신
	mSecondLastCloudY = mLastCloudY;
	mLastCloudY = firstSpawnY;

	mCloudSpawner->SetSpawnType(Engine::EObjectSpawnType::CloudPlatform);
	mCloudSpawner->SetSpawnLoopType(Engine::EObjectSpawnLoopType::Continuous);
	mCloudSpawner->SetSpawnCountType(Engine::EObjectSpawnCountType::Loop);
	mCloudSpawner->SetSpawnTime(CCupHeadGameDataBase::DataAcess.CLOUD_SPAWN_INTERVAL, true);
	mCloudSpawner->SetImmediateSpawn(false);

	// [핵심] 스폰 콜백 등록
	mCloudSpawner->SetSpawnCallback([this](Engine::CSceneObject* SpawnedObj)
		{
			auto cloud = dynamic_cast<CCloudPlatform*>(SpawnedObj);
			if (cloud)
			{
				// 1. 관리 리스트에 추가
				mAllClouds.push_back(cloud);

				// 2. 속성 설정
				cloud->mIsMoving = mCloudMovementStarted;
				cloud->mVelocity = { CCupHeadGameDataBase::DataAcess.CLOUD_MOVE_SPEED, 0.0f, 0.0f };

				// 3. 다음 구름 생성을 위해 위치 및 변수 갱신 (Update에 있던 로직 이동)
				float nextY = GetNextCloudY();
				Engine::FVector3D currentPos = mCloudSpawner->GetWorldPosition();

				mCloudSpawner->SetWorldPos({ currentPos.x, nextY, currentPos.z });

				// [중요] 다음 계산을 위해 기록 갱신
				mSecondLastCloudY = mLastCloudY;
				mLastCloudY = nextY;
			}
		});

	// mCloudSpawnTimer = 0.0f; // 더 이상 필요 없음
}

void Client::CDragonLevel::SetPlayerOnStartCloud()
{
	// 안전 장치: 구름 좌표 데이터가 없으면 실행하지 않음 (Crash 방지)
	if (mCloudYPositions.empty() || !mPlayerRenderPtr)
	{
		return;
	}

	// 첫 번째 구름의 좌표를 가져옴
	float startX = mCloudYPositions[0].x;
	float startY = mCloudYPositions[0].y;

	// 데이터베이스의 오프셋(플레이어 발 위치 보정값)을 더해서 설정
	float yOffset = CCupHeadGameDataBase::DataAcess.FCupHeadDragonLevelPostion;

	mPlayerRenderPtr->SetWorldPos({ startX, startY + yOffset, 0.0f });
}

float Client::CDragonLevel::GetNextCloudY()
{
	float randomY = 0.0f;

	// 1. 이전 구름이 너무 아래(-250 이하)에 있다면? -> 위로
	if (mSecondLastCloudY < -250.0f)
	{
		randomY = CGameEngineRandom::MainRandom.RandomFloat(50.f, 120.0f);
	}
	// 2. 이전 구름이 약간 아래(-150 이하)에 있다면? -> 위쪽 위주
	else if (mSecondLastCloudY < -150.0f)
	{
		randomY = CGameEngineRandom::MainRandom.RandomFloat(-50.0f, 120.0f);
	}
	// 3. 이전 구름이 너무 위(100 이상)에 있다면? -> 아래로
	else if (mSecondLastCloudY > 100.0f)
	{
		randomY = CGameEngineRandom::MainRandom.RandomFloat(-200.0f, -50.0f);
	}
	// 4. 중간쯤에 있다면? -> 자유롭게
	else
	{
		randomY = CGameEngineRandom::MainRandom.RandomFloat(-150.0f, 150.0f);
	}

	// SecondLastCloudY + RandomY
	return mSecondLastCloudY + randomY;
}

void CDragonLevel::Announcer_End_SoundOn(const bool& _SoundOn)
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

void CDragonLevel::DragonLevel_Background_SoundOn(const bool& _SoundOn)
{
	if (_SoundOn)
	{
		ASSET_MGR->GetSoundManager()->Play("Fiery_Frolic");
	}
}

void CDragonLevel::Free()
{
	// 점프력 복원
	if (mPlayerRenderPtr)
	{
		mPlayerRenderPtr->ResetJumpPower();
	}

	CDragonLevel::SoundFree();
}

void CDragonLevel::SoundFree()
{
	ASSET_MGR->GetSoundManager()->Stop("Fiery_Frolic");
}