#pragma once
#include <Engine/CScene.h>
#include <Engine/CSharedPtr.h>

BEGIN(Engine)
class CSceneObject;
END

BEGIN(Client)
class CPlayerObject;

class CCameraObject;
class COverWorldMap;
class COverWorldMap_Brush_Left;
class COverWorldMap_Brush_Right;
class CPlayerObject;
class CCupHead_OverWorld_Player;
class COverWorldColMap;
class CCupHeadHouse;
class CRibby;
class CRibbyWave;
class CTree_Island;
class CLeftTree;
class CDock;
class CBoat;
class CLightHouse;
class CBepi;
class CFarm;
class CDragonTower;
class CTheRootPack_Dragon;
class CTheRootPack;
class COverWorldFlag;
END

BEGIN(Client)

class COverWorldLevel : public CScene
{
public:
	COverWorldLevel();
	virtual ~COverWorldLevel();

protected:
	bool mDebug = false;
	bool mIsChangingScene = false;

protected:
	Engine::CSharedPtr<Client::CCupHead_OverWorld_Player>	mPlayerRenderPtr;
	//Engine::CSharedPtr<Client::CPlayerObject>	mPlayerRenderPtr;

protected:
	Engine::CSharedPtr<Client::CCameraObject>				mCameraRenderPtr;
	Engine::CSharedPtr<Client::COverWorldMap>				mOverWorldMapRenderPtr;
	Engine::CSharedPtr<Client::COverWorldColMap>			mOverWorldColMapRenderPtr;

protected:
	Engine::CSharedPtr<Client::COverWorldMap_Brush_Left>	mOverWorldMapLeft_BrushRenderPtr;
	Engine::CSharedPtr<Client::COverWorldMap_Brush_Right>	mOverWorldMapRight_BrushRenderPtr;
	Engine::CSharedPtr<Client::CLeftTree>					mOverWorldMapLeft_TreeRenderPtr;

protected:
	Engine::CSharedPtr<Client::CCupHeadHouse>				mCCupHeadHouseRenderPtr;
	Engine::CSharedPtr<Client::CRibby>						mCCRibbyRenderPtr;
	Engine::CSharedPtr<Client::CRibbyWave>					mCCRibbyWaveRenderPtr;
	Engine::CSharedPtr<Client::CTree_Island>				mCTree_IslandRenderPtr;

protected:
	Engine::CSharedPtr<Client::CDock>						mCDock_RenderPtr;
	Engine::CSharedPtr<Client::CBoat>						mCBoat_RenderPtr;

protected:
	Engine::CSharedPtr<Client::CLightHouse>					mCLightHouse_RenderPtr;
	Engine::CSharedPtr<Client::CBepi>						mCBepiRenderPtr;
	Engine::CSharedPtr<Client::CFarm>						mCFarmRenderPtr;
	Engine::CSharedPtr<Client::CDragonTower>				mCDragonTowerRenderPtr;

protected:
	Engine::CSharedPtr<Client::COverWorldFlag>				mFarmLevelClearCOverWorldFlag_RenderPtr;
	Engine::CSharedPtr<Client::COverWorldFlag>				mDragonLevelClearCOverWorldFlag_RenderPtr;

	//UI
protected:
	Engine::CSharedPtr<Client::CTheRootPack> mTheRootPackRenderPtr;
	Engine::CSharedPtr<Client::CTheRootPack_Dragon> mTheRootPackDragonRenderPtr;

	// 사운드
public:
	bool m_bIsOverWorldSoundbool = false;
	bool OverWorld_SoundOn(const bool& _SoundOn);
	void Sound_Free();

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

	virtual void OnFadeOutFinished() override;
	void ProcessCSceneChangeCheck();

	void StartLevelSoundOn(const bool SoundOn);


private:
	void Free();
public:

};
END

