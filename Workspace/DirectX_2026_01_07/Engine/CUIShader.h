#pragma once
#include "CGraphicShader.h"

BEGIN(Engine)
class CUIShader : public CGraphicShader
{
    friend class CShaderManager;

protected:
    CUIShader();
    virtual ~CUIShader();

public:
    BOOL Init();
};
END

