#pragma once

BEGIN(Engine)
class CSpriteComponent;
END

BEGIN(Client)
class CBossDragonMap : public CSceneObject
{
	friend class CScene;

protected:
	CBossDragonMap();
	CBossDragonMap(const CBossDragonMap& Prototype);
	CBossDragonMap(CBossDragonMap&& Prototype) noexcept;
	virtual ~CBossDragonMap();

protected:
	Engine::CSharedPtr<Engine::CSceneComponent> mRoot;
	Engine::CSharedPtr<Engine::CSpriteComponent> Background0;
	Engine::CSharedPtr<Engine::CSpriteComponent> Background1;

protected:
	Engine::FVector2D MapScale;
	const float BackgroundSpeed = 200.0f;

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

	virtual CBossDragonMap* Clone();

public:
	virtual HRESULT SceneDebugRender(FLOAT DeltaTime) override;
};
END

