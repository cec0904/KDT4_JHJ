#pragma once
#include <Engine/CSceneObject.h>

BEGIN(Engine)
template<typename T>
class CSharedPtr;
class CStaticMeshComponent;
class CSpriteComponent;
class CCameraComponent;
class CColliderAABB2D;
class CColliderPixel;
END

BEGIN(Client)
class COverWorldMap : public CSceneObject
{
	friend class CScene;

protected:
	COverWorldMap();
	COverWorldMap(const COverWorldMap& Prototype);
	COverWorldMap(COverWorldMap&& Prototype) noexcept;
	virtual ~COverWorldMap();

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

	virtual COverWorldMap* Clone();

public:
	virtual HRESULT SceneDebugRender(FLOAT DeltaTime) override;
};
END