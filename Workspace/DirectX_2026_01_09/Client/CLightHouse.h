#pragma once
#include <Engine/CSceneObject.h>

BEGIN(Engine)
class CSpriteComponent;
class CColliderOBB2D;
class CAnimation2D;
END

BEGIN(Client)
class CLightHouse : public CSceneObject
{
	friend class CScene;

public:
	CLightHouse();
	CLightHouse(const CLightHouse& Prototype);
	CLightHouse(CLightHouse&& Prototype) noexcept;
	virtual ~CLightHouse();

protected:
	Engine::CSharedPtr<Engine::CSpriteComponent> mSprite;
	Engine::CSharedPtr<Engine::CColliderOBB2D> mBody;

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

	virtual CLightHouse* Clone();

public:
	virtual HRESULT SceneDebugRender(FLOAT DeltaTime) override;
};
END

