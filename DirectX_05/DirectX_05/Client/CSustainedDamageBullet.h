#pragma once
#include <Engine/CSceneObject.h>

BEGIN(Engine)
class CStaticMeshComponent;
class CMovementComponent;
class CRotationComponent;

class CColliderOBB2D;
class CColliderSphere2D;
END


BEGIN(Client)
class CSustainedDamageBullet : public CSceneObject
{
	friend class CScene;

protected:
	CSustainedDamageBullet();
	CSustainedDamageBullet(const CSustainedDamageBullet& Prototype);
	CSustainedDamageBullet(CSustainedDamageBullet&& Prototype) noexcept;
	virtual ~CSustainedDamageBullet();

protected:
	Engine::CSharedPtr<Engine::CStaticMeshComponent> mMesh;;
	Engine::CSharedPtr<Engine::CMovementComponent> mMovement;
	Engine::CSharedPtr<Engine::CColliderSphere2D> mBody;
	Engine::CSharedPtr<Engine::CRotationComponent> mRotation;


protected:
	float mSpeed = 50.f;
	float mDistance = 300.f;
	float mDuration = 5.0f;
	//float mDamageDuration = 1.0f;
	float mRange = 450.f;

	float mPivotRotationSpeed = 180.0f;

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

public:
	void CollisionBullet(const FVector3D& HitPoint, CColliderBase* Dest);
};
END

