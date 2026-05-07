#pragma once
#include "CGraphicShader.h"

BEGIN(Engine)
class CColorMeshShader : public CGraphicShader 
{
	friend class Engine::CShaderManager;

public:
	BOOL Init() override;
};
END