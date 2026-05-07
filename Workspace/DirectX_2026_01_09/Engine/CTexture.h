#pragma once
#include "CAsset.h"

#include <EngineSDK/Header/DirectXTex/DirectXTex.h>

BEGIN(Engine)
struct FPixelColor
{
public:
	union
	{
		struct
		{
			// DirectX 이미지 포멧의 RGBA의 각각의 레이아웃 순서는
            // b, g, r a 순서임..
            // DirectX::GetPixels()
			BYTE b;
            BYTE g;
            BYTE r;
            BYTE a;
		};

        // 최종 컬러
		UINT Color = 0;
	};

public:
	// 비교 연산자
	bool operator==(const FPixelColor& Other) const
	{
		return Color == Other.Color;
	}

public:
	// 생성자
	FPixelColor() = default;
	FPixelColor(unsigned char R, unsigned char G, unsigned char B, unsigned char A)
		: r(R), g(G), b(B), a(A)
	{
	}
};
END

BEGIN(Engine)
//텍스쳐를 포현하기 위한 구조체
struct FTextureInfo
{
    // 픽셀 정보를 담기 위한 이미지
    DirectX::ScratchImage* Image = nullptr;
    // (쉐이더에 들어갈 데이터의 포멧)
    // 쉐이더 리소스 뷰 
    ID3D11ShaderResourceView* SRV = nullptr;
    //이미지 크기
    UINT Width = 0;
    UINT Height = 0;
    //파일 경로 이름
    TCHAR FileName[MAX_PATH] = {};

    ~FTextureInfo()
    {
        //Safe_Delete(Image);
        SAFE_DELETE(Image);
        //Safe_Release(SRV);
        SAFE_RELEASE(SRV);
    }
};
END

BEGIN(Engine)

class CTexture : public CAsset
{

    friend class CTextureManager;
private:
    CTexture();
    virtual ~CTexture();

private:
    //FTextureInfo* mData = nullptr;

    std::vector<FTextureInfo*> mTextureList;

public:
    const FTextureInfo* GetTexture(int Index = 0)
    {
        return mTextureList[Index];
    }

    size_t GetTextureCount() const
    {
        return mTextureList.size();
    }

public:
	// 좌표의 픽셀 색상을 가져오는 함수를 추가
	FPixelColor GetPixel(int x, int y, int TextureIndex = 0) const;
    

public:
    bool LoadTexture(const TCHAR* FileName);
    bool LoadTextureFullPath(const TCHAR* FullPath);

public:
    //텍스쳐 여러장 불러오기
    bool LoadTexture(const std::vector<const TCHAR*>& FileName);
    bool LoadTextureFullPath(const std::vector<const TCHAR*>& FullPath);
    //규칙적인 파일이름으로 여러장 불러온다.
    bool LoadTexture(const TCHAR* FileName, const TCHAR* Ext, int Count);

public:
    void SetShader(int Register, int ShaderBufferType, int TextureIndex);
    void ResetShader(int Register, int ShaderBufferType);

protected:
    bool CreateResourceView(int Index = 0);

};
END

