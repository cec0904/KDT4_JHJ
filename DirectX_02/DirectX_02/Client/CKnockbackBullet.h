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

enum class KNOCKBACK_BULLET_STATE
{
	NONE = -1,
	GO,
	KNOCKBACK,
	MAIN_TAIN,
	End
};

class CKnockbackBullet : public CSceneObject
{
private:
	friend class Engine::CScene;

protected:
	Engine::CSharedPtr<Engine::CStaticMeshComponent> mMesh;
	Engine::CSharedPtr<Engine::CSceneObject> mTarget;
	Engine::CSharedPtr<Engine::CMovementComponent> mMovement;
	Engine::CSharedPtr<Engine::CRotationComponent> mRotation;

	float mSpeed = 300.f;

	KNOCKBACK_BULLET_STATE mState = KNOCKBACK_BULLET_STATE::GO;
	// 스킬 커지는 시간
	float mTime = 2.f;
	float mTimeAcc = 0.f;

	float mPushTime = 2.f;
	float mPushAcc = 0.0f;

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

	Engine::CSceneObject* GetTarget() const
	{
		return mTarget.Get();
	}

protected:
	CKnockbackBullet();
	CKnockbackBullet(const CKnockbackBullet& Prototype);
	CKnockbackBullet(CKnockbackBullet&& Prototype) noexcept;
	virtual ~CKnockbackBullet();

public:
	virtual BOOL Init() override;
	virtual HRESULT PreUpdate(FLOAT DeltaTime) override;
	virtual HRESULT Update(FLOAT DeltaTime) override;
};
END
