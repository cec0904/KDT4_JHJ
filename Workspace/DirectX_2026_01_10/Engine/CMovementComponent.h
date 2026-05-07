#pragma once
#include "CComponent.h"

BEGIN(Engine)
class CSceneComponent;
END

BEGIN(Engine)
class CMovementComponent :  public CComponent
{
	friend class CScene;
	friend class CSceneObject;

protected:
	CMovementComponent();
	CMovementComponent(const CMovementComponent& Prototype);
	CMovementComponent(CMovementComponent&& Prototype) noexcept;
	virtual ~CMovementComponent();

protected:
	// 업데이트할 컴포넌트
	CSharedPtr<CSceneComponent> mUpdateComponent = nullptr;
	EAxis mMoveAxis = EAxis::NONE;
protected:
	// 이동할 방향벡터
	Engine::FVector3D mVelocity = {};
	// 한 프레임당 이동할 거리 벡터
	Engine::FVector3D mMoveStep = {};
	FLOAT mSpeed = 1.0f;

	// 이동 초기화 여부
	bool mVelocityInit = true;

public:
	const FVector3D& GetMoveStep() const
	{
		return mMoveStep;
	}

	const FVector3D& GetVelocity() const
	{
		return mVelocity;
	}

	float GetVelocityLength() const
	{
		return mVelocity.Length();
	}

	const FLOAT GetMoveDistance() const
	{
		FLOAT Result =  (mMoveStep.Length());

		return Result;
	}

public:

	void SetUpdateComponent(CSceneComponent* Target);

	void SetMoveSpeed(FLOAT Speed)
	{
		mSpeed = Speed;
	}

	void AddMove(const FVector3D& Dir)
	{
		mVelocity += Dir;
	}

	void SetMove(const FVector3D& Dir)
	{
		mVelocity = Dir;
	}

	void SetMoveAxis(EAxis Axis)
	{
		mMoveAxis = Axis;
	}

	void SetVelocityInit(bool VelocityInit)
	{
		mVelocityInit = VelocityInit;
	}

public:
	virtual BOOL Init()							override;
	virtual BOOL Init(const char* FileName)		override;

	virtual HRESULT PreUpdate(FLOAT DeltaTime)	override;
	virtual HRESULT Update(FLOAT DeltaTime)		override;
	virtual HRESULT PostUpdate(FLOAT DeltaTime) override;
	virtual HRESULT PostRender(FLOAT DeltaTime) override;

	virtual CMovementComponent* Clone();

	virtual void EndFrame(FLOAT DeltaTime) override;
};
END

