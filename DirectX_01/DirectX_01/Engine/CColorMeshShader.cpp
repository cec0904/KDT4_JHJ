#include "pch.h"
#include "CColorMeshShader.h"

USINGNAMESPACE(Engine)

BOOL CColorMeshShader::Init()
{
	//if (CGraphicShader::LoadVertexShader("ColorMeshVS", TEXT("ColorMesh.fx")) == FALSE)
	if (CGraphicShader::LoadVertexShader("ColorMeshVS", TEXT("ColorMesh.hlsl")) == FALSE)
	{
		return FALSE;
	}

	//if (CGraphicShader::LoadPixelShader("ColorMeshPS", TEXT("ColorMesh.fx")) == FALSE)
	if (CGraphicShader::LoadPixelShader("ColorMeshPS", TEXT("ColorMesh.hlsl")) == FALSE)
	{
		return FALSE;
	}

	CGraphicShader::AddInputLayoutDesc("POSITIONT", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 12, D3D11_INPUT_PER_VERTEX_DATA, 0);
	CGraphicShader::AddInputLayoutDesc("COLOR", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, 16, D3D11_INPUT_PER_VERTEX_DATA, 0);

	if (CGraphicShader::CreateInputLayout() == FALSE)
	{
		return FALSE;
	}

	return TRUE;
}