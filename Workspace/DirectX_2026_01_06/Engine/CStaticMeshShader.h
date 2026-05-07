#pragma once
#include "CGraphicShader.h"

BEGIN(Engine)

class CStaticMeshShader : public CGraphicShader
{
	friend class Engine::CShaderManager;

public:
	CStaticMeshShader();
	virtual ~CStaticMeshShader();

public:
	virtual BOOL Init() override;
};

END
