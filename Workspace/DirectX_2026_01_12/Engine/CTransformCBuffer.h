#pragma once
#include "CConstantBufferData.h"

BEGIN(Engine)
// 월드의 Transform 행렬 정보를 가지고 있는 상수버퍼 데이터 클래스
class CTransformCBuffer : public CConstantBufferData
{
public:
	CTransformCBuffer();
	CTransformCBuffer(const CTransformCBuffer& Data);
	CTransformCBuffer(const CTransformCBuffer&& Data)  noexcept;

	virtual ~CTransformCBuffer();

private:
	FTransformBufferInfo m_Data;

public:
	virtual BOOL Init()					override;
	virtual void UpdateBuffer()			override;

	// override로 변경
	virtual CTransformCBuffer* Clone();

public:
	void SetWorldMatrix(const FMatrix& matWorld)
	{
		m_Data.gmatWorld = matWorld;
	}
	void SetViewMatrix(const FMatrix& matView)
	{
		m_Data.gmatView = matView;
	}
	void SetProjMatrix(const FMatrix& matProj)
	{
		m_Data.gmatProj = matProj;
	}
	void SetPivot(const FVector3D& Pivot)
	{
		m_Data.Pivot = Pivot;
	}

	void SetPivot(const FVector2D& Pivot)
	{
		m_Data.Pivot.x = Pivot.x;
		m_Data.Pivot.y = Pivot.y;
	}

};
END

