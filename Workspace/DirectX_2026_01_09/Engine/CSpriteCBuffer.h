#pragma once
#include "CConstantBufferData.h"

BEGIN(Engine)

class CSpriteCBuffer : public CConstantBufferData
{
public:
    CSpriteCBuffer();
    CSpriteCBuffer(const CSpriteCBuffer& Data);
    CSpriteCBuffer(CSpriteCBuffer&& Data);
    virtual ~CSpriteCBuffer();

private:
    FSpriteCBufferInfo mData;

public:
    virtual BOOL Init() override;
    virtual void UpdateBuffer() override;

    virtual CSpriteCBuffer* Clone();

public:
    void SetTint(const FVector4D& Color)
    {
        mData.Tint = Color;
    }

	void SetCrop(const FVector4D& Area, int Use)
	{
		mData.CropArea = Area;
		mData.UseCrop = Use;
	}
};
END

