#pragma once
#include <Engine/CScene.h>
#include <Engine/CSharedPtr.h>

BEGIN(Engine)
class CSceneObject;
class CSpriteComponent;
END

BEGIN(Client)
class CCameraObject;
END


BEGIN(Client)
class CTitleLevel : public CScene
{
public:
	CTitleLevel();
	virtual ~CTitleLevel();

protected:
	bool mDebug = false;

protected:
	Engine::CSharedPtr<Client::CCameraObject> mCameraRenderPtr;
	Engine::CSharedPtr<Engine::CSceneObject> mTitleBackGroundRenderPtr;
	Engine::CSharedPtr<Engine::CSceneObject> mCupHeadAndMugManRenderPtr;
	Engine::CSharedPtr<Engine::CSceneObject> mPressButtonRenderPtr;
	Engine::CSharedPtr<Engine::CSceneObject> mHDMR_LOGO_RenderPtr;

private:
	bool mIsChangingScene = false;

public:
	virtual BOOL Init() override;
	virtual BOOL Init(const char* FileName) override;
	virtual HRESULT Update(FLOAT DeltaTime) override;


public:
	virtual void OnFadeOutFinished() override;
	virtual void ProcessCSceneChangeCheck() override;
private:
	void SoundFree();
	void Free();

public:
	virtual HRESULT SceneDebugRender(FLOAT DeltaTime) override;


	

};
END

