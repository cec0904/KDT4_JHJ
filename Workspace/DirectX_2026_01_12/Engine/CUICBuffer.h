#pragma once
#include "CAnimation2DCBuffer.h"
#include "CConstantBufferData.h"

BEGIN(Engine)

class CUICBuffer :
    public CConstantBufferData
{
public:
    CUICBuffer();
    CUICBuffer(const CUICBuffer& Data);
    CUICBuffer(CUICBuffer&& Data);
    virtual ~CUICBuffer();

private:
    FUICBufferInfo mData;

public:
    virtual BOOL Init();
    virtual void UpdateBuffer();

    virtual CUICBuffer* Clone();

public:
    void SetTint(const FVector4D& Color)
    {
        mData.BrushTint = Color;
    }

    void SetWidgetColor(const FVector4D& Color)
    {
        mData.Color = Color;
    }

    void SetTextureEnable(bool Enable)
    {
        mData.BrushTextureEnable = Enable ? 1 : 0;
    }

    void SetUV(float LTX, float LTY, float RBX, float RBY)
    {
        mData.LTUV.x = LTX;
        mData.LTUV.y = LTY;
        mData.RBUV.x = RBX;
        mData.RBUV.y = RBY;
    }

    void SetAnimationEnable(bool Enable)
    {
        mData.BrushAnimEnable = Enable ? 1 : 0;
    }

};

END

