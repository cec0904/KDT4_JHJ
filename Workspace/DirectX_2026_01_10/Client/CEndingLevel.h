#pragma once
#include <Engine/CScene.h>

BEGIN(Engine)
class CObjectSpawnPoint;
class CGameEngineRandom;
END

BEGIN(Client)
class CCameraObject;
class CEndingBook;
END

BEGIN(Client)
class CEndingLevel : public CScene
{
	friend class CScene;
public:
	CEndingLevel();
	virtual ~CEndingLevel();

protected:
	

protected:
	Engine::CSharedPtr<Client::CCameraObject>	mCameraRenderPtr;
	Engine::CSharedPtr<Client::CEndingBook>		mEndingBookRenderPtr;


protected:
	bool mDebug = false;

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
	void Free();
};
END

