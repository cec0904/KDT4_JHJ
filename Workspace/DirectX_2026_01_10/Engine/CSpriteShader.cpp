#include "pch.h"
#include "CSpriteShader.h"

USINGNAMESPACE(Engine)

CSpriteShader::CSpriteShader()
{
}

CSpriteShader::~CSpriteShader()
{
}

BOOL CSpriteShader::Init()
{
	//쉐이더 불러오기 
	//정점 쉐이더 
	if (!LoadVertexShader("SpriteVS", TEXT("Sprite.hlsl")))
	{
		return FALSE;
	}
	//픽셀 쉐이더 
	if (!LoadPixelShader("SpritePS", TEXT("Sprite.hlsl")))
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
