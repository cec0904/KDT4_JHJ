#pragma once
#include <Engine/CSceneObject.h>

BEGIN(Engine)
class CStaticMeshComponent;
class CMovementComponent;
class CRotationComponent;

template <typename T>
class CSharedPtr;
END


BEGIN(Client)

enum class GRAVITY_BULLET_STATE
{
	NONE = -1,
	GO,
	PULL,
	MAIN_TAIN,
	End
};

class CGravityBullet : public CSceneObject
{
private:
	friend class Engine::CScene;

protected:
	Engine::CSharedPtr<Engine::CStaticMeshComponent> mMesh;
	Engine::CSharedPtr<Engine::CSceneObject> mTarget;
	Engine::CSharedPtr<Engine::CMovementComponent> mMovement;
	Engine::CSharedPtr<Engine::CRotationComponent> mRotation;

	float mSpeed = 300.f;

	GRAVITY_BULLET_STATE mState = GRAVITY_BULLET_STATE::GO;
	// 스킬 커지는 시간
	float mTime = 2.f;
	float mTimeAcc = 0.f;
	// 확장, 축소하는데 걸리는 시간. 
	float mReadyTime = 1.f;
	float mMaxRange = 400.f;
	float mRangeLength = 200.f;
	float mRange = 0.f;

	float mPiviotRotationSpeed = 180.f;

	BOOL mIsPULL = false;

	BOOL mIsPUSH = false;

public:
	BOOL GetIsPull()
	{
		return mIsPULL;
	}

	void SetPull(const BOOL Value)
	{
		mIsPULL = Value;
	}

	BOOL GetIsPush()
	{
		return mIsPUSH;
	}

	void SetPush(const BOOL Value)
	{
		mIsPUSH = Value;
	}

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
	CGravityBullet();
	CGravityBullet(const CGravityBullet& Prototype);
	CGravityBullet(CGravityBullet&& Prototype) noexcept;
	virtual ~CGravityBullet();

public:
	virtual BOOL Init() override;
	virtual HRESULT PreUpdate(FLOAT DeltaTime) override;
	virtual HRESULT Update(FLOAT DeltaTime) override;


};
END

