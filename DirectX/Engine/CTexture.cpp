#include "pch.h"
#include "CTexture.h"
#include "CDevice.h"

// For DirectX_DirectXTex
#if defined(_DEBUG)
#pragma comment(lib, "../EngineSDK/Lib/DirectXTex/DirectXTexd.lib")
#else
#pragma comment(lib, "../EngineSDK/Lib/DirectXTex/DirectXTex.lib")
#endif

USINGNAMESPACE(Engine)

CTexture::CTexture()
{
	mAssetType = EAssetType::Texture;
}

CTexture::~CTexture()
{
	//20251120 추가
	size_t Size = mTextureList.size();

	for (size_t i = 0; i < Size; ++i)
	{
		SAFE_DELETE(mTextureList[i]);
	}
}

bool CTexture::LoadTexture(const TCHAR* FileName)
{
#pragma region C-Style
	/*{
		TCHAR FullPath[MAX_PATH] = {};

		lstrcpyW(FullPath, gRootPath);
		lstrcatW(FullPath, TEXT("Asset\\"));
		lstrcatW(FullPath, FileName);
	}*/
#pragma endregion C-Style

#pragma region filesystem
	// <filesystem> 에서 '/' 는 운영체제에 맞게 자동으로 '/' 또는 '\\'로 변환시켜 준다.
	std::filesystem::path FullPath = (std::filesystem::path(gRootPath) / TEXT("Asset") / FileName);
#pragma endregion filesystem

	return LoadTextureFullPath(FullPath.c_str());
}

bool CTexture::LoadTextureFullPath(const TCHAR* FullPath)
{
#pragma region C-Style
	/*{
		FTextureInfo* Texture = new FTextureInfo();
		int Length = lstrlenW(FullPath);

		// 파일이름 가져오기
		// 복사를 최소화하기 위해서..
		for (int i = 0; i < Length; ++i)
		{
			if (gRootPath[i] != FullPath[i])
			{
				lstrcpyW(Texture->FileName, &FullPath[i]);
				break;
			}
		}

		// 이미지 로드하기
		// 확장자로 이미지 불러오는 것이 달라진다.
		// 1. DDS, 2. TGA, 나머지(JPG, BMP, JPEG)

		// 확장자를 구분하여 가져온다. 대문자로 변경부터 해줄 것이다.
		TCHAR FileExt[_MAX_EXT] = {};

		_wsplitpath_s(FullPath, nullptr, 0, nullptr, 0, nullptr, 0, FileExt, _MAX_EXT);

		char ConvertExt[_MAX_EXT] = {};

		//변환에 필요한 버퍼크기를 계산
		int Count = WideCharToMultiByte(CP_ACP, 0, FileExt, -1, nullptr, 0, nullptr, nullptr);

		WideCharToMultiByte(CP_ACP, 0, FileExt, -1, ConvertExt, Count, nullptr, nullptr);

		_strupr_s(ConvertExt);

		DirectX::ScratchImage* Image = new DirectX::ScratchImage;

		if ((!strcmp(ConvertExt, ".DDS")) == true)
		{
			if (FAILED(DirectX::LoadFromDDSFile(FullPath, DirectX::DDS_FLAGS_NONE, nullptr, *Image)))
			{
				SAFE_DELETE(Texture);
				SAFE_DELETE(Image);

				ERR_MSG_BOX(".DDS 이미지를 못 가져왔습니다.");

				return false;
			}

		}
		else if ((!strcmp(ConvertExt, ".TGA")) == true)
		{
			if (FAILED(DirectX::LoadFromTGAFile(FullPath, DirectX::TGA_FLAGS_NONE, nullptr, *Image)))
			{
				SAFE_DELETE(Texture);
				SAFE_DELETE(Image);

				ERR_MSG_BOX(".TGA 이미지를 못 가져왔습니다.");

				return false;
			}
		}
		else
		{
			// PNG, JPEG, JPG, BMP 등등
			if (FAILED(DirectX::LoadFromWICFile(FullPath, DirectX::WIC_FLAGS_NONE, nullptr, *Image)))
			{
				SAFE_DELETE(Texture);
				SAFE_DELETE(Image);

				ERR_MSG_BOX("그 외 이미지를 못 가져왔습니다.");

				return false;
			}

		}
	}*/
#pragma endregion C-Style
#pragma region filesystem
	FTextureInfo* Texture = new FTextureInfo();
	// Path 객체를 생성한다잉~
	std::filesystem::path Path(FullPath);

	// Path(FullPath)의 경로 문자열과 gRootPath를 비교하여 다른 부분들을 추출하여, 
	// RelativePath에 넣는다. (한번 노션에 정리하자!)
	std::filesystem::path RelativePath = std::filesystem::relative(Path, std::filesystem::path(gRootPath));
	// 그리고 FileName에 copy를 싹싹
	lstrcpyW(Texture->FileName, RelativePath.c_str());

	// 확장자 추출하고,
	// (매개변수) : 첫글자, 마지막 글자, 목적지[DEST]까지 대문자로 바꿔준다.
	// 즉, FileExt 문자열의 모든 문자를 대문자로 변환!
	std::wstring FileExt = Path.extension().wstring();
	std::transform(FileExt.begin(), FileExt.end(), FileExt.begin(), ::towupper);

	DirectX::ScratchImage* Image = new DirectX::ScratchImage;

	// 대문자로 변환된 std::wstring 으로 비교한다!
	if (FileExt == TEXT(".DDS"))
	{
		if (FAILED(DirectX::LoadFromDDSFile(FullPath, DirectX::DDS_FLAGS_NONE, nullptr, *Image)))
		{
			SAFE_DELETE(Texture);
			SAFE_DELETE(Image);
			ERR_MSG_BOX(".DDS 이미지를 못 가져왔습니다.");
			return false;
		}
	}
	else if (FileExt == TEXT(".TGA"))
	{
		if (FAILED(DirectX::LoadFromTGAFile(FullPath, DirectX::TGA_FLAGS_NONE, nullptr, *Image)))
		{
			SAFE_DELETE(Texture);
			SAFE_DELETE(Image);
			ERR_MSG_BOX(".TGA 이미지를 못 가져왔습니다.");
			return false;
		}
	}
	else
	{
		if (FAILED(DirectX::LoadFromWICFile(FullPath, DirectX::WIC_FLAGS_NONE, nullptr, *Image)))
		{
			SAFE_DELETE(Texture);
			SAFE_DELETE(Image);
			ERR_MSG_BOX("그 외 이미지를 못 가져왔습니다.");
			return false;
		}
	}
#pragma endregion filesystem
	Texture->Image = Image;
	mTextureList.emplace_back(Texture);

	//return CreateResourceView(0);
	return CreateResourceView(0);
}

void CTexture::SetShader(int Register, int ShaderBufferType, int TextureIndex)
{
	// 정점
	if (ShaderBufferType & ENUMCLASS(ShaderType::Vertex))
	{
		CONTEXT->VSSetShaderResources(Register, 1, &mTextureList[TextureIndex]->SRV);
	}

	// 픽셀
	if (ShaderBufferType & ENUMCLASS(ShaderType::Pixel))
	{
		CONTEXT->PSSetShaderResources(Register, 1, &mTextureList[TextureIndex]->SRV);
	}

	// 헐
	if (ShaderBufferType & ENUMCLASS(ShaderType::Hull))
	{
		CONTEXT->HSSetShaderResources(Register, 1, &mTextureList[TextureIndex]->SRV);
	}

	//도메인
	if (ShaderBufferType & ENUMCLASS(ShaderType::Domain))
	{
		CONTEXT->DSSetShaderResources(Register, 1, &mTextureList[TextureIndex]->SRV);
	}

	// 지오메트리
	if (ShaderBufferType & ENUMCLASS(ShaderType::Geometry))
	{
		CONTEXT->GSSetShaderResources(Register, 1, &mTextureList[TextureIndex]->SRV);
	}

	// 컴퓨트
	if (ShaderBufferType & ENUMCLASS(ShaderType::Compute))
	{
		CONTEXT->CSSetShaderResources(Register, 1, &mTextureList[TextureIndex]->SRV);
	}
}

void CTexture::ResetShader(int Register, int ShaderBufferType)
{
	// ComPtr로 변경 예정
	ID3D11ShaderResourceView* SRV = nullptr;

	// 정점
	if (ShaderBufferType & ENUMCLASS(ShaderType::Vertex))
	{
		CONTEXT->VSSetShaderResources(Register, 1, &SRV);
	}

	// 픽셀
	if (ShaderBufferType & ENUMCLASS(ShaderType::Pixel))
	{
		CONTEXT->PSSetShaderResources(Register, 1, &SRV);
	}

	// 헐
	if (ShaderBufferType & ENUMCLASS(ShaderType::Hull))
	{
		CONTEXT->HSSetShaderResources(Register, 1, &SRV);
	}

	//도메인
	if (ShaderBufferType & ENUMCLASS(ShaderType::Domain))
	{
		CONTEXT->DSSetShaderResources(Register, 1, &SRV);
	}

	// 지오메트리
	if (ShaderBufferType & ENUMCLASS(ShaderType::Geometry))
	{
		CONTEXT->GSSetShaderResources(Register, 1, &SRV);
	}

	// 컴퓨트
	if (ShaderBufferType & ENUMCLASS(ShaderType::Compute))
	{
		CONTEXT->CSSetShaderResources(Register, 1, &SRV);
	}
}

bool CTexture::CreateResourceView(int Index)
{
	if (FAILED(DirectX::CreateShaderResourceView(
		DEVICE,
		mTextureList[Index]->Image->GetImages(),
		mTextureList[Index]->Image->GetImageCount(),
		mTextureList[Index]->Image->GetMetadata(),
		&mTextureList[Index]->SRV)))
	{
		ERR_MSG_BOX("쉐이더 리소스 생성 실패!");

		return false;
	}

	mTextureList[Index]->Width = (UINT)mTextureList[Index]->Image->GetImages()[0].width;
	mTextureList[Index]->Height = (UINT)mTextureList[Index]->Image->GetImages()[0].height;

	return true;
}
