#include "pch.h"
#include "CMaterial.h"

#include "CScene.h"
#include "CTexture.h"
#include "CShaderManager.h"
#include "CAssetManager.h"
#include "CSceneAssetManager.h"
#include "CMaterialCBuffer.h"
#include "CTextureManager.h"

#include "CDevice.h"

USINGNAMESPACE(Engine)

ID3D11SamplerState* CMaterial::mSampler[ETextureSamplerType::End];

CMaterial::CMaterial()
{
	mCBuffer = new CMaterialCBuffer();
	mCBuffer->Init();
}

CMaterial::CMaterial(const CMaterial& Material)
{
	mCBuffer = new CMaterialCBuffer;
	mCBuffer->Init();

	mTextureList.clear();

	mPS = Material.mPS;
	mBaseColor = Material.mBaseColor;
	mOpacity = Material.mOpacity;
	mSamplerType = Material.mSamplerType;

	mCBuffer->SetBaseColor(mBaseColor);
	mCBuffer->SetOpacity(mOpacity);

	size_t Size = Material.mTextureList.size();

	for (size_t i = 0; i < Size; ++i)
	{
		FMaterialTextureInfo* Info = new FMaterialTextureInfo();
		*Info = *Material.mTextureList[i];

		mTextureList.emplace_back(Info);
	}

	if (!mTextureList.empty())
	{
		//텍스쳐가 사용하는 상수버퍼가 있으면 여기에 작업해준다. 
		mCBuffer->SetTextureSize(
			mTextureList[0]->Texture->GetTexture(0)->Width,
			mTextureList[0]->Texture->GetTexture(0)->Height);
	}

	m_RefCnt = 0;

}

CMaterial::~CMaterial()
{
	CMaterial::Free();
}

HRESULT CMaterial::SetSampler(ETextureSamplerType::Type Type)
{
	D3D11_SAMPLER_DESC Desc = {};
	ZeroMemory(&Desc, sizeof(Desc));

	//MIN : 축소
	//MAG : 확대
	//MIP : MipMap 사용하겠다. 
	switch (Type)
	{
	case ETextureSamplerType::Point:
	{
		Desc.Filter = D3D11_FILTER_MIN_MAG_MIP_POINT;

		break;
	}
	case ETextureSamplerType::Linear:
	{
		Desc.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;

		break;
	}
	case ETextureSamplerType::Anisotropic:
	{
		Desc.Filter = D3D11_FILTER_ANISOTROPIC;

		break;
	}
	default:
	{
		ERR_MSG_BOX("없는 필터링 입니다.");

		break;
	}
	}

	
	// WRAP	: UV 0 ~ 1을 벗어나면 다시 0~ 1 사이로 반복한다.
	// MIRROR	: UV 0 ~ 1을 벗어나면 거울에 비친것처럼 반전되어 반복한다.
	// CLAMP	:  UV 0 ~ 1을 벗어나면 가장자리 픽셀 색상으로 고정된다.
	
	Desc.AddressU = D3D11_TEXTURE_ADDRESS_WRAP;
	Desc.AddressV = D3D11_TEXTURE_ADDRESS_WRAP;
	Desc.AddressW = D3D11_TEXTURE_ADDRESS_WRAP;

	//LOD 사용시 필요하다.
	//우리는 사용안할것이기에 필요없다. 
	Desc.MipLODBias = 0.0f;
	Desc.MaxAnisotropy = static_cast<UINT>(1.0f);
	// 샘플링 비교 함수
	Desc.ComparisonFunc = D3D11_COMPARISON_NEVER;
	Desc.MinLOD = -FLT_MAX;
	Desc.MaxLOD = FLT_MAX;

	if (FAILED(DEVICE->CreateSamplerState(&Desc, &mSampler[Type])))
	{
		return E_FAIL;
	}

	return S_OK;
}

void CMaterial::DestorySampler()
{
	size_t Size = ETextureSamplerType::End;

	for (size_t i = 0; i < Size; ++i)
	{
		SAFE_RELEASE(mSampler[i]);
	}
}

void CMaterial::AddTexture(class CTexture* Texture, int Register, int ShaderBufferType, int TextureIndex)
{
	FMaterialTextureInfo* TexInfo = new FMaterialTextureInfo();

	//사용할 텍스처
	TexInfo->Texture = Texture;
	//텍스처의 이름
	TexInfo->Name = Texture->GetName();
	// 레지스터 번호
	TexInfo->Register = Register;
	// 쉐이더 타입이 무엇인지
	TexInfo->ShaderBufferType = ShaderBufferType;
	// 텍스처의 인덱스
	TexInfo->TextureIndex = TextureIndex;

	//텍스쳐가 사용하는 상수버퍼가 있으면 여기에 작업해준다. 
	mCBuffer->SetTextureSize(
		TexInfo->Texture->GetTexture(TextureIndex)->Width,
		TexInfo->Texture->GetTexture(TextureIndex)->Height);

	// Vector에 넣어준다.
	mTextureList.emplace_back(TexInfo);
}

void CMaterial::AddTexture(const std::string& Name, int Register, int ShaderBufferType, int TextureIndex)
{
	FMaterialTextureInfo* TexInfo = new FMaterialTextureInfo;

	//Texture 정보를 찾아온다.
	//머티리얼 꼭 Scene이 있을때 생성된다고 보장이 없다.
	if (mScene)
	{
		//Scene->SceneAssetManager 통해서
		TexInfo->Texture = mScene->GetAssetManager()->FindTexture(Name);
	}
	else
	{
		//AssetManager 에서 TextureManager통해서 가져올수도 있다.
		TexInfo->Texture = CAssetManager::Get_Instance()->Get_TextureManger()->FindTexture(Name);
	}

	TexInfo->Name = TexInfo->Texture->GetName();
	TexInfo->Register = Register;
	TexInfo->ShaderBufferType = ShaderBufferType;
	TexInfo->TextureIndex = TextureIndex;

	//텍스쳐가 사용하는 상수버퍼가 있으면 여기에 작업해준다. 
	mCBuffer->SetTextureSize(
		TexInfo->Texture->GetTexture(TextureIndex)->Width,
		TexInfo->Texture->GetTexture(TextureIndex)->Height);


	mTextureList.emplace_back(TexInfo);

}

void CMaterial::AddTexture(const std::string& Name, const TCHAR* FileName, int Register, int ShaderBufferType,
	int TextureIndex)
{
	FMaterialTextureInfo* TexInfo = new FMaterialTextureInfo;

	//Texture 정보를 찾아온다.
	//머티리얼 꼭 Scene이 있을때 생성된다고 보장이 없다.
	if (mScene)
	{
		//Scene->SceneAssetManager 통해서
		if (!mScene->GetAssetManager()->LoadTexture(Name, FileName))
		{
			SAFE_DELETE(TexInfo);
			return;
		}

		TexInfo->Texture = mScene->GetAssetManager()->FindTexture(Name);
	}
	else
	{
		if (!CAssetManager::Get_Instance()->Get_TextureManger()->LoadTexture(Name, FileName))
		{
			SAFE_DELETE(TexInfo);
			return;
		}
		//AssetManager 에서 TextureManager통해서 가져올수도 있다.
		TexInfo->Texture = CAssetManager::Get_Instance()->Get_TextureManger()->FindTexture(Name);
	}


	TexInfo->Name = TexInfo->Texture->GetName();
	TexInfo->Register = Register;
	TexInfo->ShaderBufferType = ShaderBufferType;
	TexInfo->TextureIndex = TextureIndex;

	//텍스쳐가 사용하는 상수버퍼가 있으면 여기에 작업해준다. 
	mCBuffer->SetTextureSize(
		TexInfo->Texture->GetTexture(TextureIndex)->Width,
		TexInfo->Texture->GetTexture(TextureIndex)->Height);

	mTextureList.emplace_back(TexInfo);
}

void CMaterial::SetPixelShader(const std::string& Name)
{
	//해당 픽셀쉐이더 있어?
	const FMaterialPixelShader* mps = CShaderManager::Get_Instance()->FindPixelShader(Name);

	//없으면 리턴
	if (!mps)
	{
		return;
	}
	
	// 있으면 메터리얼 mPS에 넣어줘!
	mPS = mps->PS;
}

void CMaterial::SetPixelShader(const std::string& Name, const char* EntryName, const TCHAR* FileName)
{
	//해당 픽셀쉐이더 있어?
	const FMaterialPixelShader* mps = CShaderManager::Get_Instance()->FindPixelShader(Name);

	// 없으면 
	if (!mps)
	{
		// 리턴
		return;
	}

	// 있으면 메터리얼 mPS에 넣어줘!
	mPS = mps->PS;
}

void CMaterial::ClearShader()
{
	mPS = nullptr;
}

void CMaterial::SetBaseColor(const FVector4D& Color)
{
	mBaseColor = Color;
	mCBuffer->SetBaseColor(Color);
}

void CMaterial::SetBaseColor(float r, float g, float b, float a)
{
	mBaseColor = FVector4D(r, g, b, a);
	mCBuffer->SetBaseColor(mBaseColor);
}

void CMaterial::SetOpacity(float Opacity)
{
	mOpacity = Opacity;
	mCBuffer->SetOpacity(Opacity);
}

void CMaterial::SetSamplerType(ETextureSamplerType::Type SamplerType)
{
	mSamplerType = SamplerType;
}

void CMaterial::SetMaterial()
{
	//상수버퍼 셋팅
	mCBuffer->UpdateBuffer();

	//샘플러 셋팅
	CONTEXT->PSSetSamplers(0, 1, &mSampler[mSamplerType]);

	//픽셀쉐이더 셋팅
	if (mPS)
	{
		CONTEXT->PSSetShader(mPS, nullptr, 0); CONTEXT->PSSetShader(mPS, nullptr, 0);
	}

	size_t TextureCount = mTextureList.size();

	for (size_t i = 0; i < TextureCount; ++i)
	{
		mTextureList[i]->Texture->SetShader(mTextureList[i]->Register
			, mTextureList[i]->ShaderBufferType
			, mTextureList[i]->TextureIndex);
	}
}

void CMaterial::ResetMaterial()
{
	size_t TextureCount = mTextureList.size();

	for (size_t i = 0; i < TextureCount; ++i)
	{
		mTextureList[i]->Texture->ResetShader(mTextureList[i]->Register, mTextureList[i]->ShaderBufferType);
	}

}

CMaterial* CMaterial::Clone()
{
	return new CMaterial(*this);
}

void CMaterial::Free()
{
	SAFE_DELETE(mCBuffer);

	// vector의 사이즈를 가져와!
	size_t Size = mTextureList.size();

	// 돌면서 해제
	for (size_t i = 0; i < Size; ++i)
	{
		SAFE_DELETE(mTextureList[i]);
	}
}
