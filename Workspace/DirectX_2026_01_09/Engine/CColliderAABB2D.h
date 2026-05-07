#pragma once
#include "CColliderBase.h"

BEGIN(Engine)

class CColliderAABB2D : public CColliderBase
{
	friend class CScene;
	friend class CSceneObject;

protected:
	CColliderAABB2D();
	CColliderAABB2D(const CColliderAABB2D& Prototype);
	CColliderAABB2D(CColliderAABB2D&& Prototype) noexcept;
	virtual ~CColliderAABB2D();

protected:
	FVector2D mBoxSize = {};
	//최대 최소값 
	FAABB2D mAABB = {};

	bool mCollisionDebug = true;

public:
	void SetBoxSize(const FVector2D& Size)
	{
		mBoxSize = Size;
	}

	void SetBoxSize(float x, float y)
	{
		mBoxSize.x = x;
		mBoxSize.y = y;
	}
public:
	const FAABB2D& GetBox() const
	{
		return mAABB;
	}

	const FVector2D& GetBoxSize() const
	{
		return mBoxSize;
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

	virtual CColliderAABB2D* Clone();

public:
	virtual bool Collision(FVector3D& HitPoint, CColliderBase* Dest) override;
};
END



