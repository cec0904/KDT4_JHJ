#pragma once
#include "CColliderBase.h"

BEGIN(Engine)

class CColliderOBB2D : public CColliderBase
{
	friend class CScene;
	friend class CSceneObject;

protected:
	CColliderOBB2D();
	CColliderOBB2D(const CColliderOBB2D& Prototype);
	CColliderOBB2D(CColliderOBB2D&& Prototype) noexcept;
	virtual ~CColliderOBB2D();

protected:
	// 충돌체의 크기
	FVector2D mBoxSize = {};
	// OBB 충돌체의 정보
	FOBB2D mBoxInfo = {};

	bool mCollisionDebug = true;

public:
	const FOBB2D& GetBox() const
	{
		return mBoxInfo;
	}

	const FVector2D& GetBoxSize() const
	{
		return mBoxSize;
	}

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
	virtual BOOL Init()							override;
	virtual BOOL Init(const char* FileName)		override;

	virtual HRESULT PreUpdate(FLOAT DeltaTime)	override;
	virtual HRESULT Update(FLOAT DeltaTime)		override;
	virtual HRESULT PostUpdate(FLOAT DeltaTime) override;
	virtual HRESULT Collision(FLOAT DeltaTime)	override;
	virtual HRESULT PreRender(FLOAT DeltaTime)	override;
	virtual HRESULT Render(FLOAT DeltaTime)		override;
	virtual HRESULT PostRender(FLOAT DeltaTime) override;

	virtual CColliderOBB2D* Clone()				override;

public:
	virtual bool Collision(FVector3D& HitPoint, CColliderBase* Dest);
};
END



