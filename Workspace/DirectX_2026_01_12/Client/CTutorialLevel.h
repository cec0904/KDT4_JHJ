#pragma once
#include <Engine/CScene.h>
#include <Engine/CSharedPtr.h>

BEGIN(Engine)
class CSceneObject;
END

BEGIN(Client)
class CCameraObject;
class CCupHead;
END

BEGIN(Client)
class CTutorialLevel : public CScene
{
public:
	CTutorialLevel();
	virtual ~CTutorialLevel();

protected:
	bool mDebug = false;

protected:
	Engine::CSharedPtr<Client::CCameraObject>	mCameraRenderPtr;
	Engine::CSharedPtr<Engine::CSceneObject>	mColRenderPtr;
	Engine::CSharedPtr<Client::CCupHead>		mPlayerRenderPtr;
	Engine::CSharedPtr<Engine::CSceneObject>	mTutorialMapRenderPtr;
	Engine::CSharedPtr<Engine::CSceneObject>	mTargetRenderPtr;

protected:
	Engine::CSharedPtr<Engine::CSceneObject> mParryBeadBaseRenderPtr;

	Engine::CSharedPtr<Engine::CSceneObject> mParryBeadFirstRenderPtr;
	Engine::CSharedPtr<Engine::CSceneObject> mParryBeadSecondRenderPtr;
	Engine::CSharedPtr<Engine::CSceneObject> mParryBeadThirdRenderPtr;

protected:
	Engine::CSharedPtr<Engine::CSceneObject> mDoorRenderPtr;

public:
	virtual BOOL Init() override;
	virtual BOOL Init(const char* FileName) override;
	virtual HRESULT PreUpdate(FLOAT DeltaTime) override;
	virtual HRESULT Update(FLOAT DeltaTime) override;
	//virtual HRESULT PostRender(FLOAT DeltaTime) override;

public:
	virtual HRESULT SceneDebugRender(FLOAT DeltaTime) override;
	virtual void OnFadeOutFinished() override;

	void ProcessCSceneChangeCheck();
private:
	bool mIsChangingScene = false;

	// 사운드 함수
public:
	bool m_bIsTutorialSoundbool = false;
	bool Tutorial_SoundOn(const bool& _SoundOn);
private:
	void SoundFree();
	void Free();
};
END

