#include "pch.h"
#include "CUIShader.h"

USINGNAMESPACE(Engine)

CUIShader::CUIShader()
{
}

CUIShader::~CUIShader()
{
}

BOOL CUIShader::Init()
{
	//쉐이더 불러오기 
	//정점 쉐이더 
	if (!LoadVertexShader("UIVS", TEXT("UI.hlsl")))
	{
		return FALSE;
	}
	//픽셀 쉐이더 
	if (!LoadPixelShader("UIPS", TEXT("UI.hlsl")))
	{
		return FALSE;
	}

	//레이아웃 정보 만들어주기
	AddInputLayoutDesc("POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 12, D3D11_INPUT_PER_VERTEX_DATA, 0);
	AddInputLayoutDesc("TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 8, D3D11_INPUT_PER_VERTEX_DATA, 0);

	if (!CreateInputLayout())
	{
		return FALSE;
	}

	return TRUE;
}