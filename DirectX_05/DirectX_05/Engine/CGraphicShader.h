#pragma once
#include "CShader.h"

BEGIN(Engine)
class CGraphicShader abstract : public CShader 
{
	friend class CShaderManager;

private:
    //입력 레이아웃 
   // 정점 구조가 어떻게 구성되어 있는지 알려주는 것이다. 
   // FVertexColor == VS_Input_Color  같은 타입이다 라고 알려주는 것이다. 매칭시켜준다. 
    ComPtr<ID3D11InputLayout> mInputLayout;

    //레지스터에 지정을 위한 구조체 이다. 
    std::vector<D3D11_INPUT_ELEMENT_DESC> mvecDesc;

    UINT mInputLayerSize = 0;

    //해당 쉐이더 클래스가 사용할 쉐이더들 들고있는다. 

    //정점 쉐이더 
    ComPtr<ID3D11VertexShader> mVS;  //쉐이더의 객체
    // 쉐이더를 컴파일 해서 들고있을 버퍼 Blob이다. 
    ComPtr<ID3DBlob> mVSBlob;    // 컴파일된 쉐이더를 담고있는 버퍼 

    //픽셀 쉐이더 
    ComPtr<ID3D11PixelShader> mPS;
    ComPtr<ID3DBlob> mPSBlob;

    //훌 쉐이더 
    ComPtr<ID3D11HullShader> mHS;
    ComPtr<ID3DBlob> mHSBlob;

    //도메인 쉐이더 
    ComPtr<ID3D11DomainShader> mDS;
    ComPtr<ID3DBlob> mDSBlob;

    //지오메트리 쉐이더 
    ComPtr<ID3D11GeometryShader> mGS;
    ComPtr<ID3DBlob> mGSBlob;

protected:
   CGraphicShader();
   virtual ~CGraphicShader();

public:
    void AddInputLayoutDesc(const char* Sementic, unsigned int SementicIndex, DXGI_FORMAT Fmt, unsigned int InputSlot, unsigned int Size, D3D11_INPUT_CLASSIFICATION InputSlotClass, unsigned int InstanceDataStepRate);
    BOOL CreateInputLayout();

    // 쉐이더를 불러오는 함수
    BOOL LoadVertexShader(const char* EntryName, const TCHAR* FileName);
    BOOL LoadPixelShader(const char* EntryName, const TCHAR* FileName);
    BOOL LoadHullShader(const char* EntryName, const TCHAR* FileName);
    BOOL LoadDomainShader(const char* EntryName, const TCHAR* FileName);
    BOOL LoadGeometryShader(const char* EntryName, const TCHAR* FileName);

public:
    virtual BOOL Init() override;

    // final 
    // 이 함수는 더이상 오버라이딩 하지 않겠다. 
    virtual void SetShader() final;
};
END

