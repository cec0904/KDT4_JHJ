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
class CDragonLevelCollisionMap : public CSceneObject
{
	friend class CScene;

protected:
	CDragonLevelCollisionMap();
	CDragonLevelCollisionMap(const CDragonLevelCollisionMap& Prototype);
	CDragonLevelCollisionMap(CDragonLevelCollisionMap&& Prototype) noexcept;
	virtual ~CDragonLevelCollisionMap();

protected:
	float mOpcity = 1.0f;

public:
	virtual BOOL Init() override;
	virtual BOOL Init(const char* FileName) override;
	virtual HRESULT PreUpdate(FLOAT DeltaTime) override;
	virtual HRESULT Update(FLOAT DeltaTime) override;
	virtual HRESULT PostUpdate(FLOAT DeltaTime) override;
	virtual HRESULT PreRender(FLOAT DeltaTime) override;
	virtual HRESULT Render(FLOAT DeltaTime) override;
	virtual HRESULT PostRender(FLOAT DeltaTime) override;

public:
	virtual HRESULT SceneDebugRender(FLOAT DeltaTime) override;

protected:
	Engine::CSharedPtr<Engine::CSpriteComponent> mSprite;
	Engine::CSharedPtr<Engine::CColliderPixel> mPixelCollider;
};
END
