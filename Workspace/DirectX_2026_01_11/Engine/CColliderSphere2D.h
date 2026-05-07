#pragma once
#include "CColliderBase.h"

BEGIN(Engine)

class CColliderSphere2D : public CColliderBase
{
	//CSceneComponent 꺼 기본 복사 
	friend class CScene;
	friend class CSceneObject;

protected:
	CColliderSphere2D();
	CColliderSphere2D(const CColliderSphere2D& Prototype);
	CColliderSphere2D(CColliderSphere2D&& Prototype) noexcept;
	virtual ~CColliderSphere2D();

protected:
	//반지름 
	float mRadius = 50.f;

public:
	float GetRadius()
	{
		return mRadius;
	}

	void SetRadius(float Radius)
	{
		mRadius = Radius;
	}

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

	virtual CColliderSphere2D* Clone();

public:
	virtual bool Collision(FVector3D& HitPoint, CColliderBase* Dest) override;

};

END

