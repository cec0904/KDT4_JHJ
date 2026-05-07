#pragma once
#include "CGraphicShader.h"
BEGIN(Engine)
class CFrameMeshShader : public CGraphicShader
{
	friend class Engine::CShaderManager;

public:
	CFrameMeshShader();
	virtual ~CFrameMeshShader();

public:
	virtual BOOL Init() override;
};
END

