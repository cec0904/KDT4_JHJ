#pragma once
#include <Engine/CScene.h>

BEGIN(Engine)
class CObjectSpawnPoint;
class CGameEngineRandom;
END

BEGIN(Client)
class CCameraObject;
class CBossDragonMap;
class CCloudPlatform;
class CCupHead;

class CReadyWidget;
class CKnockOutWidget;
class CYouDiedWidget;

class CDragonBasePhase1;
class CDragonBasePhase2;
class CDragonLevelCollisionMap;
END

BEGIN(Client)
class CDragonLevel : public CScene
{
	friend class CScene;
public:
	CDragonLevel();
	virtual ~CDragonLevel();

protected:
	Engine::CSharedPtr<Client::CReadyWidget>		mReadyWidgetRenderPtr;
	Engine::CSharedPtr<Client::CYouDiedWidget>		mYouDiedWidgetRenderPtr;
	Engine::CSharedPtr<Client::CKnockOutWidget>		mKnockOutWidgetRenderPtr;

protected:
	Engine::CSharedPtr<Client::CCameraObject> mCameraRenderPtr;

protected:
	Engine::CSharedPtr<Client::CBossDragonMap> mBossDragonMapRenderPtr;

protected:
	Engine::CSharedPtr<Client::CCloudPlatform> mCloudPlatform;

protected:
	Engine::CSharedPtr<Client::CCupHead> mPlayerRenderPtr;



protected:
	Engine::CSharedPtr<Client::CDragonBasePhase1> mDragonPhase1;
	Engine::CSharedPtr<Client::CDragonBasePhase2> mDragonPhase2;


protected:
	bool mDebug = false;

protected:
	Engine::CSharedPtr <Client::CDragonLevelCollisionMap> mCollisionRenderPtr;

	Engine::CSharedPtr<Engine::CObjectSpawnPoint> mCloudSpawner;

	// 초기 배치용 좌표들
	std::vector<Engine::FVector3D> mCloudYPositions;

	
	// 마지막 구름 Y
	float mLastCloudY = 0.0f; 
	// 전전 구름 Y
	float mSecondLastCloudY = 0.0f;
	float mCloudSpawnTimer = 0.0f;

	/// <summary>
	/// 다음 구름 플랫폼의 Y좌표를 구하는 함수
	/// </summary>
	/// <returns>다음 구름 플랫폼의 Y 좌표</returns>
	float GetNextCloudY();

protected:
	std::vector<Engine::CSharedPtr<CCloudPlatform>> mInitialClouds;

	// [추가] 모든 구름(초기 + 동적 생성)을 관리하는 벡터
	std::vector<Engine::CSharedPtr<CCloudPlatform>> mAllClouds;

public:
	std::vector<Engine::CSharedPtr<CCloudPlatform>>& GetInitialClouds()
	{
		return mInitialClouds;
	}

	std::vector<Engine::CSharedPtr<CCloudPlatform>>& GetAllClouds()
	{
		return mInitialClouds;
	}

	// 구름 이동 시작 여부
	bool mCloudMovementStarted = false;

public:
	virtual BOOL Init() override;
	virtual BOOL Init(const char* FileName) override;
	HRESULT Input(FLOAT DeltaTime) override;
	virtual HRESULT PreUpdate(FLOAT DeltaTime) override;
	virtual HRESULT Update(FLOAT DeltaTime) override;
	HRESULT PostUpdate(FLOAT DeltaTime) override;
	HRESULT Collision(FLOAT DeltaTime) override;

	HRESULT Render(FLOAT DeltaTime) override;
	void RenderUI(FLOAT DeltaTime) override;
	void EndFrame(FLOAT DeltaTime) override;
public:
	virtual HRESULT SceneDebugRender(FLOAT DeltaTime) override;

	void OnFadeOutFinished() override;
	void ProcessCSceneChangeCheck();

public:
	void SpawnInitialClouds();
	void CreateCloudSpawner();
	void SetPlayerOnStartCloud();

public:
	void Announcer_End_SoundOn(const bool& _SoundOn);
	void DragonLevel_Background_SoundOn(const bool& _SoundOn);

private:
	void Free();
	void SoundFree();

};
END