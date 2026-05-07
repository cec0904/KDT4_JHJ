#pragma once
#include <Engine/CSceneObject.h>


BEGIN(Engine)
class CStaticMeshComponent;
class CMovementComponent;
class CRotationComponent;
class CColliderSphere2D;

template <typename T>
class CSharedPtr;
END

BEGIN(Client)
enum eBLADESTATUS;
END

BEGIN(Client)

class CTalonBullet : public CSceneObject
{
	friend class Engine::CScene;

protected:
	Engine::CSharedPtr<Engine::CStaticMeshComponent> mMesh;
	Engine::CSharedPtr<Engine::CSceneObject> mTarget;
	Engine::CSharedPtr<Engine::CMovementComponent> mMovement;
	Engine::CSharedPtr<Engine::CRotationComponent> mRotation;
	Engine::CSharedPtr<Engine::CColliderSphere2D> mBody;
protected:

	float mSpeed = 300.f;
	Client::eBLADESTATUS mState;
	// 스킬 커지는 시간
	float mTime = 2.f;
	float mTimeAcc = 0.f;
	// 확장, 축소하는데 걸리는 시간. 
	float mReadyTime = 1.f;	
	float mMaxRange = 400.f;
	float mRangeLength = 200.f;
	float mRange = 0.f;

	float mPivotRotationSpeed = 180.f;

public:
	float GetBulletSpeed() const
	{
		return mSpeed;
	}

	void SetBulletSpeed(const float& Speed)
	{
		mSpeed = Speed;
	}

	void SetTarget(CSceneObject* Target)
	{
		mTarget = Target;
	}

protected:
	CTalonBullet();
	CTalonBullet(const CTalonBullet& Prototype);
	CTalonBullet(CTalonBullet&& Prototype) noexcept;
	virtual ~CTalonBullet();

public:
	virtual BOOL Init() override;
	virtual HRESULT PreUpdate(FLOAT DeltaTime) override;
	virtual HRESULT Update(FLOAT DeltaTime) override;

public:
	void CollisionBullet(const FVector3D& HitPoint, CColliderBase* Dest);
};

END

