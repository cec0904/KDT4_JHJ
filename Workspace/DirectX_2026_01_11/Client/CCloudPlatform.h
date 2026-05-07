#pragma once
#include <Engine/CSceneObject.h>

BEGIN(Engine)
class CSceneComponent;
class CSpriteComponent;
class CColliderPixel;
class CAnimation2D;
class CStateManager;
class CColliderBase;
END

BEGIN(Client)
class CCloudPlatform : public CSceneObject
{
	friend class CScene;

protected:
	CCloudPlatform();
	CCloudPlatform(const CCloudPlatform& Prototype);
	CCloudPlatform(CCloudPlatform&& Prototype) noexcept;
	virtual ~CCloudPlatform();

protected:
	Engine::CSharedPtr<Engine::CSceneComponent> mRoot;
	Engine::CSharedPtr<Engine::CSpriteComponent> mSpritePixel;
	Engine::CSharedPtr<Engine::CSpriteComponent> mSprite;

protected:
	std::unique_ptr<Engine::CStateManager> mStateManager;

public:
	bool mDebug = false;
	float mOpacity = 1.0f;

protected:
	CAnimation2D* mAnimation = nullptr;

protected:
	Engine::CSharedPtr<Engine::CColliderPixel> mPixelCollider;

public:
	Engine::FVector3D mVelocity = Engine::FVector3D::Zero;
	bool mIsMoving = false;

public:
	const bool& GetCloudPlatformMoving()
	{

	}

	void SetCloundPlatfromMoving(const bool& _Active)
	{

	}

public:
	virtual BOOL Init() override;
	virtual BOOL Init(const char* FileName) override;
	virtual HRESULT PreUpdate(FLOAT DeltaTime) override;
	virtual HRESULT Update(FLOAT DeltaTime) override;

	virtual CCloudPlatform* Clone();
	virtual HRESULT SceneDebugRender(FLOAT DeltaTime) override;

public:
	void OnCollisionBegin(const Engine::FVector3D& HitPoint, Engine::CColliderBase* Dest);
	void OnCollisionOverlap(const Engine::FVector3D& HitPoint, Engine::CColliderBase* Dest);
	void OnCollisionEnd(Engine::CColliderBase* Dest);

public:
	void StateManagerBeginPlay();

public:
	void	SetOpacity(const FLOAT& _Opacity);
	void	SetDebugPixel(const bool& Active);
	float	GetOpacity() const;

};
END

