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
	Texture->Image->GetImages()->format;
	int RSVNumber = (int)mTextureList.size();

	mTextureList.emplace_back(Texture);
	
	//여기까지해서 이미지 정보를 불러왔다.
	return CreateResourceView(RSVNumber);
}

bool CTexture::LoadTexture(const std::vector<const TCHAR*>& FileName)
{
	size_t Size = FileName.size();

	for (size_t i = 0; i < Size; ++i)
	{
		if (!LoadTexture(FileName[i]))
		{
			return false;
		}
	}

	return true;
}

bool CTexture::LoadTextureFullPath(const std::vector<const TCHAR*>& FullPath)
{
	size_t Size = FullPath.size();

	for (size_t i = 0; i < Size; ++i)
	{
		if (!LoadTextureFullPath(FullPath[i]))
		{
			return false;
		}
	}

	return true;

}

bool CTexture::LoadTexture(const TCHAR* FileName, const TCHAR* Ext, int Count)
{
	for (int i = 0; i < Count; ++i)
	{
		//파일이름 인덱스 . 확장자
		//Frame0.PNG
		TCHAR _FileName[MAX_PATH] = {};

		wsprintf(_FileName, TEXT("%s%d.%s"), FileName, i, Ext);

		if (!LoadTexture(_FileName))
		{
			return false;
		}
	}
	return true;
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

FPixelColor CTexture::GetPixel(int x, int y, int TextureIndex) const
{
	// 인덱스가 음수거나, 인덱스가 List사이즈 보다 같거나 크면, 
	if (TextureIndex < 0 || TextureIndex >= mTextureList.size())
	{
		return FPixelColor(0, 0, 0, 0);
	}

	const FTextureInfo* Info = mTextureList[TextureIndex];
	
	// nullptr이야?
	if (nullptr == Info || nullptr == Info->Image || nullptr == Info->Image->GetPixels() )
	{
		// 0, 0, 0, 0 반환
		return FPixelColor(0, 0, 0, 0);
	}

	// 해당 좌표 x,가 음수거나 , Width 값보다 같거나 크면, y도 음수거나 Height보다 같거나 크면,
	if (x < 0 || x >= (INT)Info->Width || y < 0 || y >= (INT)Info->Height)
	{
		// 0, 0, 0, 0 반환
		return FPixelColor(0, 0, 0, 0);
	}

	// ScratchImage에서 메타데이터를 통해 포맷 정보를 가져옴.
	const DirectX::TexMetadata& metadata = Info->Image->GetMetadata();
	// Fmt로 텍스처 포멧을 가져온다.
	const DXGI_FORMAT& Fmt = metadata.format;
	const DirectX::Image* image = Info->Image->GetImage(0, 0, 0);

	// 이미지의 픽셀의 첫번쨰(시작) 주소
	uint8_t* pixels = image->pixels;
	// 이미지의 한행을 저장하기 위한 너비 바이트 수
	size_t rowPitch = image->rowPitch;

	//Fmt 분기
	switch (Fmt)
	{
	case DXGI_FORMAT_B8G8R8A8_UNORM:
	case DXGI_FORMAT_B8G8R8A8_UNORM_SRGB:
	case DXGI_FORMAT_B8G8R8X8_UNORM:
	{
		//uint8_t* pixelPtr = pixels + (static_cast<size_t>(y) * rowPitch) + (static_cast<size_t>(x) * 4);

		// 한 줄의 시작 위치로 이동
		uint8_t* rowStart = pixels + (y * rowPitch);

		// 그 줄에서 x번째 픽셀 위치로 이동
		uint8_t* pixelPtr = rowStart + (x * 4);

		
		// 메모리 순서(B,G,R,A)에 맞춰 생성자로 색상 값을 집어넣는다.
		// RED == RED
		BYTE PixelRed = pixelPtr[2];
		// GREEN == GREEN
		BYTE PixelGreen = pixelPtr[1];
		// BLUE == BLUE
		BYTE PixelBlue = pixelPtr[0];
		// ALPHA == ALPHA
		BYTE PixelAlpha = pixelPtr[3];
		
		/*return FPixelColor(
			pixelPtr[2], 
			pixelPtr[1], 
			pixelPtr[0], 
			pixelPtr[3]);*/

		Engine::FPixelColor PixelColor = { PixelRed, PixelGreen, PixelBlue, PixelAlpha };

		return PixelColor;
	}
	// === RGB 계열 (Red가 첫 번째) - 추가! ===
	case DXGI_FORMAT_R8G8B8A8_UNORM:
	case DXGI_FORMAT_R8G8B8A8_UNORM_SRGB:
	{
		uint8_t* rowStart = pixels + (y * rowPitch);
		uint8_t* pixelPtr = rowStart + (x * 4);

		// 메모리 순서: [R, G, B, A]
		BYTE PixelRed = pixelPtr[0];  // Red는 인덱스 0
		BYTE PixelGreen = pixelPtr[1];  // Green은 인덱스 1
		BYTE PixelBlue = pixelPtr[2];  // Blue는 인덱스 2
		BYTE PixelAlpha = pixelPtr[3];  // Alpha는 인덱스 3

		return FPixelColor(PixelRed, PixelGreen, PixelBlue, PixelAlpha);
	}
	default:
		// 지원하지 않는 포맷의 경우
		ERR_MSG_BOX("지원하지 않는 포멧입니다.");

		return FPixelColor(0, 0, 0, 0);
	}
}

//FPixelColor CTexture::GetPixel(int x, int y, int TextureIndex) const
//{
//	// 인덱스가 음수거나, 인덱스가 List사이즈 보다 같거나 크면, 
//	if (TextureIndex < 0 || TextureIndex >= mTextureList.size())
//	{
//		return FPixelColor(0, 0, 0, 0);
//	}
//
//	const FTextureInfo* Info = mTextureList[TextureIndex];
//
//	// nullptr이야?
//	if (nullptr == Info || nullptr == Info->Image || nullptr == Info->Image->GetPixels())
//	{
//		// 0, 0, 0, 0 반환
//		return FPixelColor(0, 0, 0, 0);
//	}
//
//	// 해당 좌표 x,가 음수거나 , Width 값보다 같거나 크면, y도 음수거나 Height보다 같거나 크면,
//	if (x < 0 || x >= (INT)Info->Width || y < 0 || y >= (INT)Info->Height)
//	{
//		// 0, 0, 0, 0 반환
//		return FPixelColor(0, 0, 0, 0);
//	}
//
//	// ScratchImage에서 메타데이터를 통해 포맷 정보를 가져옴.
//	const DirectX::TexMetadata& metadata = Info->Image->GetMetadata();
//	// Fmt로 텍스처 포멧을 가져온다.
//	const DXGI_FORMAT& Fmt = metadata.format;
//	const DirectX::Image* image = Info->Image->GetImage(0, 0, 0);
//
//	// 이미지의 픽셀의 첫번쨰(시작) 주소
//	uint8_t* pixels = image->pixels;
//	// 이미지의 한행을 저장하기 위한 너비 바이트 수
//	size_t rowPitch = image->rowPitch;
//
//	//Fmt 분기
//	switch (Fmt)
//	{
//	case DXGI_FORMAT_B8G8R8A8_UNORM:
//	case DXGI_FORMAT_B8G8R8A8_UNORM_SRGB:
//	case DXGI_FORMAT_B8G8R8X8_UNORM:
//	{
//		//uint8_t* pixelPtr = pixels + (static_cast<size_t>(y) * rowPitch) + (static_cast<size_t>(x) * 4);
//
//		// 한 줄의 시작 위치로 이동
//		uint8_t* rowStart = pixels + (y * rowPitch);
//
//		// 그 줄에서 x번째 픽셀 위치로 이동
//		uint8_t* pixelPtr = rowStart + (x * 4);
//
//
//		// 메모리 순서(B,G,R,A)에 맞춰 생성자로 색상 값을 집어넣는다.
//		// RED == RED
//		BYTE PixelRed = pixelPtr[2];
//		// GREEN == GREEN
//		BYTE PixelGreen = pixelPtr[1];
//		// BLUE == BLUE
//		BYTE PixelBlue = pixelPtr[0];
//		// ALPHA == ALPHA
//		BYTE PixelAlpha = pixelPtr[3];
//
//		/*return FPixelColor(
//			pixelPtr[2],
//			pixelPtr[1],
//			pixelPtr[0],
//			pixelPtr[3]);*/
//
//		Engine::FPixelColor PixelColor = { PixelRed, PixelGreen, PixelBlue, PixelAlpha };
//
//		return PixelColor;
//	}
//	default:
//		// 지원하지 않는 포맷의 경우
//		ERR_MSG_BOX("지원하지 않는 포멧입니다.");
//
//		return FPixelColor(0, 0, 0, 0);
//	}
//}
