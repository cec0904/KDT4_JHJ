#pragma once
#include "CComponent.h"

BEGIN(Engine)
class CSceneComponent;
END

BEGIN(Engine)
class CRotationComponent : public CComponent
{
	friend class CScene;
	friend class CSceneObject;

protected:
	CRotationComponent();
	CRotationComponent(const CRotationComponent& Prototype);
	CRotationComponent(CRotationComponent&& Prototype)  noexcept;
	virtual ~CRotationComponent();

protected:
	//업데이트할 컴포넌트 
	CSharedPtr<CSceneComponent> mUpdateComponent = nullptr;
	EAxis mMoveAxis = EAxis::NONE;

protected:
	// 회전 방향 
	FVector3D mVelocity = {};
	// 한 프레임당 이동할 거리 벡터 
	FVector3D mRotationStep = {};
	//이동 초기화 여부 
	bool mVelocityInit = true;

public:
	const FVector3D& GetRotationStep() const
	{
		return mRotationStep;
	}

	float GetRotationDistance() const
	{
		return mRotationStep.Length();
	}

	void SetUpdateComponent(CSceneComponent* Target);
	void AddMove(const FVector3D& Rot)
	{
		mVelocity += Rot;
	}

	void AddMoveX(float x)
	{
		mVelocity.x += x;
	}

	void AddMoveY(float y)
	{
		mVelocity.y += y;
	}

	void AddMoveZ(float z)
	{
		mVelocity.z += z;
	}

	void SetMove(const FVector3D& Rot)
	{
		mVelocity = Rot;
	}

	void SetMoveX(float x)
	{
		mVelocity.x = x;
	}

	void SetMoveY(float y)
	{
		mVelocity.y = y;
	}

	void SetMoveZ(float z)
	{
		mVelocity.z = z;
	}

	void SetVelocityInit(bool VelocityInit)
	{
		mVelocityInit = VelocityInit;
	}



	//시점 함수 
public:
	virtual BOOL Init()							override;
	virtual BOOL Init(const char* FileName)		override;

	virtual HRESULT PreUpdate(FLOAT DeltaTime)	override;
	virtual HRESULT Update(FLOAT DeltaTime)		override;
	virtual HRESULT PostUpdate(FLOAT DeltaTime) override;
	virtual HRESULT PostRender(FLOAT DeltaTime) override;

	virtual CRotationComponent* Clone();


	virtual void EndFrame(FLOAT DeltaTime) override;
};
END

