#include "pch.h"
#include "CFrameMeshShader.h"

using namespace Engine;

CFrameMeshShader::CFrameMeshShader()
{
}

CFrameMeshShader::~CFrameMeshShader()
{
}

BOOL CFrameMeshShader::Init()
{
	//if (CGraphicShader::LoadVertexShader("ColorMeshVS", TEXT("ColorMesh.fx")) == FALSE)
	if (CGraphicShader::LoadVertexShader("FrameMeshVS", TEXT("ColorMesh.hlsl")) == FALSE)
	{
		return FALSE;
	}

	//if (CGraphicShader::LoadPixelShader("ColorMeshPS", TEXT("ColorMesh.fx")) == FALSE)
	if (CGraphicShader::LoadPixelShader("FrameMeshPS", TEXT("ColorMesh.hlsl")) == FALSE)
	{
		return FALSE;
	}

	CGraphicShader::AddInputLayoutDesc("POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 12, D3D11_INPUT_PER_VERTEX_DATA, 0);
	
	if (CGraphicShader::CreateInputLayout() == FALSE)
	{
		return FALSE;
	}

	return TRUE;
}
