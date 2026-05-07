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
	//Engine::CSharedPtr<Engine::CSceneObject> mTarget;
	std::vector<Engine::CSharedPtr<Engine::CSceneObject>> mTargets;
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

	// 타겟 추가 (기존 타겟을 유지하면서 새 타겟 추가)
	void AddTarget(CSceneObject* Target)
	{
		if (Target)
		{
			mTargets.push_back(Target);
		}
	}

	// 특정 오브젝트가 타겟 리스트에 있는지 확인
	BOOL IsTarget(Engine::CSceneObject* Object) const
	{
		for (const auto& target : mTargets)
		{
			if (target.Get() == Object)
				return TRUE;
		}
		return FALSE;
	}

	//Engine::CSceneObject* GetTarget() const
	//{
	//	return mTarget.Get();
	//}

	const std::vector<Engine::CSharedPtr<Engine::CSceneObject>>& GetTargets() const
	{
		return mTargets;
	}


	// 범위 체크
	BOOL IsInRange(Engine::CSceneObject* Object) const
	{
		if (!Object || !mMesh)
			return FALSE;

		Engine::FVector3D bulletPos = mMesh->GetWorldPosition();
		Engine::FVector3D objectPos = Object->GetWorldPosition();

		float distance = (objectPos - bulletPos).Length();

		return distance <= mMaxRange;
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
