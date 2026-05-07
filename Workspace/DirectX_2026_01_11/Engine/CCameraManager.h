#pragma once
#include <Engine/Engine_Defines.h>

BEGIN(Engine)
class CCameraComponent;
END

BEGIN(Engine)
class CCameraManager
{
	friend class CScene;

private:
	CCameraManager();
	virtual ~CCameraManager();

private:
	CSharedPtr<CCameraComponent> mViewTarget = nullptr;
	//기본 단위행렬
	FMatrix mIdentity;

public:
	CCameraComponent* GetViewTarget() const
	{
		return mViewTarget;
	}

	const FMatrix& GetViewMatrix() const;
	const FMatrix& GetProjMatrix() const;
	const FVector3D& GetCameraWorldPos() const;

	void SetViewTarget(CCameraComponent* ViewTarget);
public:
	bool Init();
	void Update(float DeltaTime);
};
END