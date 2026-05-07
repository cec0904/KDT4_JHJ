#pragma once
#include "CSceneComponent.h"

BEGIN(Engine)
enum class eCameraProjectionType
{
	Orthographic,
	Perspective
};

class CCameraComponent : public CSceneComponent
{
	friend class CScene;
	friend class CSceneObject;

protected:
	CCameraComponent();
	CCameraComponent(const CCameraComponent& Prototype);
	CCameraComponent(CCameraComponent&& Prototype) noexcept;
	virtual ~CCameraComponent();

protected:
	FMatrix mmatView;
	FMatrix mmatProj;
	// 카메라 투영 방식
	eCameraProjectionType  mProjType = eCameraProjectionType::Orthographic;

	float mViewAngle = 90.f;
	float mWidth = 1280.f;
	float mHeight = 720.0f;

	float mViewDistance = 1000.0f;
public:
	const FMatrix& GetViewMatrix() const 
	{
		return mmatView;
	}

	const FMatrix& GetProjMatrix() const
	{
		return mmatProj;
	}

public:
	void SetProjectionType(eCameraProjectionType Type);

	void SetViewAngle(float Angle)
	{
		mViewAngle = Angle;
		SetProjectionType(mProjType);
	}

	void SetViewResolution(float Width, float Height)
	{
		mWidth = Width;
		mHeight = Height;
		SetProjectionType(mProjType);
	}

	void SetViewDistance(float Value)
	{
		mViewDistance = Value;
		SetProjectionType(mProjType);
	}
protected:
	CCameraComponent* m_Parent = nullptr;
	std::vector<CSharedPtr<CCameraComponent>> m_ChildList = {};

public:
	virtual BOOL Init()							override;
	virtual BOOL Init(const char* FileName)		override;

	virtual HRESULT PreUpdate(FLOAT DeltaTime)	override;
	virtual HRESULT Update(FLOAT DeltaTime)		override;
	virtual HRESULT PostUpdate(FLOAT DeltaTime) override;
	virtual HRESULT Collision(FLOAT DeltaTime)	override;
	virtual HRESULT PreRender(FLOAT DeltaTime)	override;
	virtual HRESULT Render(FLOAT DeltaTime)		override;
	virtual HRESULT PostRender(FLOAT DeltaTime) override;

	virtual CCameraComponent* Clone();
};

END

