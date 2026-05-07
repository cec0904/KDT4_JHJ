#pragma once
#include <Engine/CSceneObject.h>

BEGIN(Engine)
class CAnimation2D;
class CSpriteComponent;
class CColliderOBB2D;
END

BEGIN(Client)
class COverWorldFlag :	public CSceneObject
{
	friend class CScene;

public:
	COverWorldFlag();
	COverWorldFlag(const COverWorldFlag& Prototype);
	COverWorldFlag(COverWorldFlag&& Prototype) noexcept;
	virtual ~COverWorldFlag();

protected:
	Engine::CSharedPtr<Engine::CSpriteComponent> mSprite;
	Engine::CSharedPtr<Engine::CColliderOBB2D> mBody;

	CAnimation2D* mAnimation = nullptr;

protected:
	bool bIsOnceActive = false;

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

	virtual COverWorldFlag* Clone();

public:
	virtual HRESULT SceneDebugRender(FLOAT DeltaTime) override;

public:
	void SetEnable(const bool& _Active);
	void OnceEnable(const bool& _Active);

};
END

