#pragma once
#include "CAsset.h"

// Mesh라는 친구가 모양도 가지고 있고, 어떻게 그릴지 쉐이더도 가지고 있고,
// 이미지(Texture>도 가지고 있을 것이다.
// 어떤 텍스처를 사용하는지
// 어떤 쉐이더를 사용하는지

BEGIN(Engine)
namespace ETextureSamplerType
{
	enum Type
	{
        // 참조될 위치에서 가장 가까운 색을 픽셀의 값으로 취하는 방식
		Point,
        // 선형 텍셀 주변의 색을 보간하여, 픽셀의 값을 취하는 방식
		Linear,
        // 방향에 따라서 물체의 성질이 달라지기 떄문에, 에일리어싱이 일어난다. 이를 방지학기위한 샘플러 필터링 모드이다.
		Anisotropic,

        Clamp,
		End
	};
}
END

BEGIN(Engine)
//머티리얼이 들고있을 텍스쳐 정보
struct FMaterialTextureInfo
{
    //텍스쳐 이름 
    std::string Name;
    //사용할 텍스쳐
    CSharedPtr<class CTexture> Texture;
    //텍스쳐를 넣을 레지스터 번호
    int Register = 0;
    // ShaderBufferType 쉐이더 타입도 넣어준다. 
    int ShaderBufferType = ENUMCLASS(ShaderType::Pixel);
    // 텍스쳐 인덱스
    int TextureIndex = 0;
};
END

BEGIN(Engine)
class CMaterialCBuffer;
END

BEGIN(Engine)

class CMaterial : public CAsset
{
    friend class CMaterialManager;

protected:
	CMaterial();
    CMaterial(const CMaterial& Material);
	virtual ~CMaterial();

private:
    //샘플러
    //샘플러는 종류마다 만들어서 돌려쓴다!
    static ID3D11SamplerState* mSampler[ETextureSamplerType::End];

private:
    //샘플러 만들기 함수
    static HRESULT SetSampler(ETextureSamplerType::Type Type);
    static void DestorySampler();

protected:
    //머티리얼의 구성 요소
    // 텍스쳐 리스트 
    std::vector<FMaterialTextureInfo*> mTextureList;
    // 해당 머티리얼을 그리는 픽셀 쉐이더
    ID3D11PixelShader* mPS = nullptr;

    FVector4D mBaseColor = FVector4D::White;

    // 0 ~ 1 사이의 불투명도를 지정한다.
    float mOpacity = 1.0f;

    // 머티리얼용 상수버퍼 등록
    CMaterialCBuffer* mCBuffer = nullptr;

    // 이미지 텍스쳐 같이 쌍으로 들어가야할 데이터가 샘플러
    ETextureSamplerType::Type mSamplerType = ETextureSamplerType::Linear;

public:
    //텍스쳐 가져오기
    // CTexture 를 넣어주는 방법 
    void AddTexture(class CTexture* Texture,
        int Register,
        int ShaderBufferType = ENUMCLASS(ShaderType::Pixel),
        int TextureIndex = 0);

    //Name으로 찾아와서 텍스쳐를 넣어주는 바업
    void AddTexture(const std::string& Name,
        int Register,
        int ShaderBufferType = ENUMCLASS(ShaderType::Pixel),
        int TextureIndex = 0);

    //파일 이름으로 텍스쳐 매니져에서 로드 후 추가하기 
    void AddTexture(const std::string& Name,
        const TCHAR* FileName,
        int Register,
        int ShaderBufferType = ENUMCLASS(ShaderType::Pixel),
        int TextureIndex = 0);


    //PS
    //쉐이더 가져오기 
    void SetPixelShader(const std::string& Name);
    void SetPixelShader(const std::string& Name, const char* EntryName, const TCHAR* FileName);
    void ClearShader();

    //베이스컬러
    void SetBaseColor(const FVector4D& Color);
    void SetBaseColor(float r, float g, float b, float a);

    //불투명도
    void SetOpacity(float Opacity);

    //샘플러 타입
    void SetSamplerType(ETextureSamplerType::Type SamplerType);

    //그리기 용도로 
    void SetMaterial();
    void ResetMaterial();

    CMaterial* Clone();

private:
    void Free();
};
END