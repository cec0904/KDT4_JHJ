#pragma once
#include <Engine/CSceneObject.h>
#include "Client/Client_Enum.h"

BEGIN(Engine)
class CStaticMeshComponent;
class CMovementComponent;
class CRotationComponent;

template <typename T>
class CSharedPtr;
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
protected:

	float mSpeed = 300.f;
	eBLADESTATUS mState = eBLADESTATUS::BS_EXTEND;
	// 스킬 커지는 시간
	float mTime = 2.f;
	float mTimeAcc = 0.f;
	// 확장, 축소하는데 걸리는 시간. 
	float mReadyTime = 1.f;	
	float mMaxRange = 400.f;
	float mRangeLength = 200.f;
	float mRange = 0.f;

	float mPiviotRotationSpeed = 180.f;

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

};

END

