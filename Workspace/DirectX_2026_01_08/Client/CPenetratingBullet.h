#pragma once
#include <Engine/CSceneObject.h>


BEGIN(Engine)
template<typename T>
class CSharedPtr;

class CStaticMeshComponent;
class CSpriteComponent;
class CMovementComponent;
class CRotationComponent;
class CColliderAABB2D;
class CColliderOBB2D;
END

class CPenetratingBullet : public CSceneObject
{
	friend class CScene;

protected:
	CPenetratingBullet();
	CPenetratingBullet(const CPenetratingBullet& Prototype);
	CPenetratingBullet(CPenetratingBullet&& Prototype) noexcept;
	virtual ~CPenetratingBullet();

protected:
	//Engine::CSharedPtr<Engine::CStaticMeshComponent> mMesh;
	Engine::CSharedPtr<Engine::CSpriteComponent> mMesh;
	Engine::CSharedPtr<Engine::CMovementComponent> mMovement;
	//Engine::CSharedPtr<Engine::CColliderAABB2D> mBody;
	Engine::CSharedPtr<Engine::CColliderSphere2D> mBody;
	Engine::CSharedPtr<Engine::CRotationComponent> mRotation;

protected:
	float mSpeed = 200.f;
	float mPivotRotationSpeed = 180.0f;

	int mCount = 0;
public:
	float GetBulletSpeed() const
	{
		return mSpeed;
	}

	void SetBulletSpeed(const float& Speed)
	{
		mSpeed = Speed;
	}

public:
	virtual BOOL Init() override;
	virtual BOOL Init(const char* FileName) override;
	virtual HRESULT PreUpdate(FLOAT DeltaTime) override;
	virtual HRESULT Update(FLOAT DeltaTime) override;
	virtual HRESULT PreRender(FLOAT DeltaTime) override;
	virtual HRESULT Render(FLOAT DeltaTime) override;
	virtual HRESULT PostRender(FLOAT DeltaTime) override;

private:
	void CollisionBullet(const FVector3D& HitPoint, class CColliderBase* Dest);
};

