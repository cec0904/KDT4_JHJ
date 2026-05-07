#pragma once
#include <Engine/CScene.h>

BEGIN(Engine)
class CObjectSpawnPoint;
END

BEGIN(Client)
class CCameraObject;
END

BEGIN(Client)
class CFarmStageBackMap;
class CFarmStageGroundMap;
class CFarmMapStem;
class CFarmMapDirt;
class CFarmMapFront;
class CFarmLevelCollisionMap;
class CCupHead;

class CReadyWidget;
class CKnockOutWidget;
class CYouDiedWidget;

class CPotatoBase;
class COnionBase;
END

BEGIN(Client)
class CFarmLevel : public CScene
{

	friend class CScene;
public:
	CFarmLevel();
	virtual ~CFarmLevel();

protected:
	bool mDebug = false;

protected:
	Engine::CSharedPtr<Client::CCameraObject> mCameraRenderPtr;
protected:
	Engine::CSharedPtr<Client::CFarmStageBackMap> mFarmBackRenderPtr;
	Engine::CSharedPtr<Client::CFarmMapDirt> mFarmMapDirtRenderPtr;
	Engine::CSharedPtr<Client::CFarmMapStem> mFarmStemRenderPtr;
	Engine::CSharedPtr<Client::CFarmStageGroundMap> mFarmStageRenderPtr;
	Engine::CSharedPtr<Client::CFarmMapFront> mFarmFrontRenderPtr;

protected:
	Engine::CSharedPtr<Client::CFarmLevelCollisionMap> mCollisionRenderPtr;

protected:
	Engine::CSharedPtr<Client::CCupHead> mPlayerRenderPtr;

protected:
	// UI
	Engine::CSharedPtr<Client::CReadyWidget>		mReadyWidgetRenderPtr;
	Engine::CSharedPtr<Client::CKnockOutWidget>		mKnockOutWidgetRenderPtr;
	Engine::CSharedPtr<Client::CYouDiedWidget>		mYouDiedWidgetRenderPtr;

/// <summary>
/// Boss
/// </summary>
protected:
	Engine::CSharedPtr<Client::CPotatoBase> mCPotatoBossRenderPtr;
	Engine::CSharedPtr<Engine::CObjectSpawnPoint> mCOnionBossRenderPtr;
	Engine::CSharedPtr<Engine::CObjectSpawnPoint> mCCarrotBossRenderPtr;

protected:
	bool bIsOnceActiveRender = false;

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

private:
	void SoundFree();
	void Free();
public:
	void Announcer_End_SoundOn(const bool& _SoundOn);
	void FarmLevel_Background_SoundOn(const bool& _SoundOn);

};
END