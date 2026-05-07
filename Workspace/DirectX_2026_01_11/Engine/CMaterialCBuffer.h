#pragma once
#include "CConstantBufferData.h"

BEGIN(Engine)
class CMaterialCBuffer : public CConstantBufferData
{
public:
    CMaterialCBuffer();
    CMaterialCBuffer(const CMaterialCBuffer& Data);
    CMaterialCBuffer(CMaterialCBuffer&& Data);
    virtual ~CMaterialCBuffer();

private:
    FMaterialCBufferInfo mData;

public:
    virtual BOOL Init() override;
    virtual void UpdateBuffer() override;

    virtual CMaterialCBuffer* Clone();

public:
    void SetBaseColor(const FVector4D& Color)
    {
        mData.BaseColor = Color;
    }

    void SetOpacity(float Opacity)
    {
        mData.Opacity = Opacity;
    }

    void SetTextureSize(int Width, int Height)
    {
        mData.TextureWidth = Width;
        mData.TextureHeight = Height;
    }

};
END