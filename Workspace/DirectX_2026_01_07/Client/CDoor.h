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
class CAnimation2D;
END


BEGIN(Client)
class CDoor : public CSceneObject
{
	friend class CScene;

protected:
	CDoor();
	CDoor(const CDoor& Prototype);
	CDoor(CDoor&& Prototype) noexcept;
	virtual ~CDoor();

	// 밑둥
protected:
	Engine::CSharedPtr<Engine::CSceneComponent>		mRootRenderPtr;
	Engine::CSharedPtr<Engine::CColliderAABB2D>		mColliderBodyRenderPtr;
	Engine::CSharedPtr<Engine::CSpriteComponent>	mSpriteRenderPtr;

protected:
	// 투명도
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


	virtual CDoor* Clone();
public:
	virtual HRESULT SceneDebugRender(FLOAT DeltaTime) override;

private:
	void CollisionCDoorBegin(const FVector3D& HitPoint, class CColliderBase* Dest);
	void CollisionCDoorOverlap(const FVector3D& HitPoint, class CColliderBase* Dest);
	void CollisionCDoorEnd(class CColliderBase* Dest);
public:







};
END

