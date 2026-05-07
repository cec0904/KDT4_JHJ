#pragma once
#include <Engine/CSceneObject.h>

BEGIN(Engine)
class CSpriteComponent;
END

BEGIN(Client)
class CFarmStageBackMap : public CSceneObject
{
	friend class CScene;

protected:
	CFarmStageBackMap();
	CFarmStageBackMap(const CFarmStageBackMap& Prototype);
	CFarmStageBackMap(CFarmStageBackMap&& Prototype) noexcept;
	virtual ~CFarmStageBackMap();

protected:
	Engine::CSharedPtr<Engine::CSpriteComponent> mSprite;

protected:
	float mOpcity = 1.0f;

public:
	virtual BOOL Init() override;
	virtual BOOL Init(const char* FileName) override;
	virtual HRESULT PreUpdate(FLOAT DeltaTime) override;
	virtual HRESULT Update(FLOAT DeltaTime) override;
	virtual HRESULT PostUpdate(FLOAT DeltaTime) override;
	virtual HRESULT Collision(FLOAT DeltaTime) override;
	virtual HRESULT PreRender(FLOAT DeltaTime) override;
	virtual HRESULT Render(FLOAT DeltaTime) override;
	virtual HRESULT PostRender(FLOAT DeltaTime) override;

	virtual CFarmStageBackMap* Clone();

public:
	virtual HRESULT SceneDebugRender(FLOAT DeltaTime) override;
};
END

