#include "pch.h"
#include "CStaticMeshShader.h"

USINGNAMESPACE(Engine)

CStaticMeshShader::CStaticMeshShader()
{

}

CStaticMeshShader::~CStaticMeshShader()
{

}

BOOL CStaticMeshShader::Init()
{
	//if (CGraphicShader::LoadVertexShader("ColorMeshVS", TEXT("ColorMesh.fx")) == FALSE)
	if (CGraphicShader::LoadVertexShader("MeshVS", TEXT("Mesh.hlsl")) == FALSE)
	{
		return FALSE;
	}

	//if (CGraphicShader::LoadPixelShader("ColorMeshPS", TEXT("ColorMesh.fx")) == FALSE)
	if (CGraphicShader::LoadPixelShader("DefaultMaterialPS", TEXT("Mesh.hlsl")) == FALSE)
	{
		return FALSE;
	}

	CGraphicShader::AddInputLayoutDesc("POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 12, D3D11_INPUT_PER_VERTEX_DATA, 0);
	CGraphicShader::AddInputLayoutDesc("TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 8, D3D11_INPUT_PER_VERTEX_DATA, 0);

	if (CGraphicShader::CreateInputLayout() == FALSE)
	{
		return FALSE;
	}

	return TRUE;
}
