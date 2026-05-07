#pragma once
#include "CGraphicShader.h"

BEGIN(Engine)

class CSpriteShader : public CGraphicShader
{
    friend class CShaderManager;

protected:
    CSpriteShader();
    virtual ~CSpriteShader();

public:
    virtual BOOL Init() override;
};

END

