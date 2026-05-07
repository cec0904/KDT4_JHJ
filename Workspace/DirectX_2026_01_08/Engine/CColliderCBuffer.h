#pragma once
#include "CConstantBufferData.h"

BEGIN(Engine)
class CColliderCBuffer : public CConstantBufferData
{

public:
    CColliderCBuffer();
    CColliderCBuffer(const CColliderCBuffer& Data);
    CColliderCBuffer(CColliderCBuffer&& Data);

    virtual ~CColliderCBuffer();

private:
    FColliderCBufferInfo mData;

public:
    virtual BOOL Init()         override;
    virtual void UpdateBuffer() override;

    virtual CColliderCBuffer* Clone();

public:
    void SetColor(float r, float g, float b, float a)
    {
        mData.Color = FVector4D(r, g, b, a);
    }

	void SetColor(FVector4D _Color)
	{
		mData.Color = _Color;
	}

};
END
