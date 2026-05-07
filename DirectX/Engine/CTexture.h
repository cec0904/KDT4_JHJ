#pragma once
#include "CAsset.h"

#include <EngineSDK/Header/DirectXTex/DirectXTex.h>

BEGIN(Engine)
//텍스쳐를 포현하기 위한 구조체
struct FTextureInfo
{
    // 픽셀 정보를 담기 위한 이미지 정보
    DirectX::ScratchImage* Image = nullptr;
    // 쉐이더 리소스 뷰 (쉐이더에 들어갈 데이터의 포멧을 만든다)
    ID3D11ShaderResourceView* SRV = nullptr;
    //이미지 크기
    unsigned int Width = 0;
    unsigned int Height = 0;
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
    bool LoadTexture(const TCHAR* FileName);
    bool LoadTextureFullPath(const TCHAR* FullPath);

public:
    void SetShader(int Register, int ShaderBufferType, int TextureIndex);
    void ResetShader(int Register, int ShaderBufferType);

protected:
    bool CreateResourceView(int Index = 0);

};
END

