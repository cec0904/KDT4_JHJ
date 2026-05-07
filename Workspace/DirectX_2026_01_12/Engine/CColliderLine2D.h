#pragma once
#include "CColliderBase.h"

BEGIN(Engine)

class CColliderLine2D : public CColliderBase
{
	friend class CScene;
	friend class CSceneObject;

protected:
	CColliderLine2D();
	CColliderLine2D(const CColliderLine2D& Prototype);
	CColliderLine2D(CColliderLine2D&& Prototype) noexcept;
	virtual ~CColliderLine2D();

protected:
	//진선의 방향 
	EAxis mLineAxis = EAxis::Y;
	float mDist = 100.f;
	FLine2D mLineInfo;

public:
	void SetLineAxis(EAxis Axis);
	void SetLineDistance(float Dist)
	{
		mDist = Dist;
	}
	const FLine2D& GetLine()
	{
		return mLineInfo;
	}

	const EAxis GetLineAxis()
	{
		return mLineAxis;
	}


public:
	virtual BOOL Init();
	virtual BOOL Init(const char* FileName);
	virtual HRESULT PreUpdate(FLOAT DeltaTime);
	virtual HRESULT Update(FLOAT DeltaTime);
	virtual HRESULT PostUpdate(FLOAT DeltaTime);
	virtual HRESULT Collision(FLOAT DeltaTime);
	virtual HRESULT PreRender(FLOAT DeltaTime);
	virtual HRESULT Render(FLOAT DeltaTime);
	virtual HRESULT PostRender(FLOAT DeltaTime);
	virtual CColliderLine2D* Clone();

public:
	virtual bool Collision(FVector3D& HitPoint, CColliderBase* Dest);

};

END

