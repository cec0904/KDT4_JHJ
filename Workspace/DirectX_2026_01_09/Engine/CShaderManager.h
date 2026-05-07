#pragma once
#include "CSharedPtr.h"
#include "CShader.h"

BEGIN(Engine)
// 머티리얼용 픽셀쉐이더 구조체 
struct FMaterialPixelShader
{
	//
	ID3DBlob* Blob = nullptr;
	ID3D11PixelShader* PS = nullptr;

	~FMaterialPixelShader()
	{
		SAFE_RELEASE(Blob);
		SAFE_RELEASE(PS);
	}
};
END

BEGIN(Engine)
class CConstantBuffer;
END

BEGIN(Engine)
class CShaderManager
{
	DECLARE_SINGLETON(CShaderManager)

private:
	CShaderManager();
	virtual ~CShaderManager();

private:
	//쉐이더를 저장하는 자료구조
	std::unordered_map<std::string, CSharedPtr<CShader>> m_ShaderMap;
	//상수버퍼를 저장하는 자료구조
	std::unordered_map<std::string, CSharedPtr<CConstantBuffer>> m_CBufferMap;

	//머테리얼이 사용할 픽셀쉐이더를 저장하는 자료구조
	std::unordered_map<std::string, FMaterialPixelShader*> mPixelShaderMap;
public:
	// 쉐이더 클래스 생성 해주기
	template <typename T>
	BOOL CreateShader(const std::string& Name)
	{
		CShader* Shader = CShaderManager::FindShader(Name);

		if (Shader != nullptr)
		{
			return TRUE;
		}

		Shader = new T();

		if (Shader->Init() == FALSE)
		{
			//Safe_Delete(Shader);
			SAFE_DELETE(Shader);
			return FALSE;
		}

		m_ShaderMap.insert(std::make_pair(Name, Shader));


		return TRUE;
	}
	CShader* FindShader(const std::string& Name);
	void ReleaseShader(const std::string& Name);

public:
	bool CreateContantBuffer(const std::string& Name, int Size, int Register, int ShaderBufferType);
	CConstantBuffer* FindCBuffer(const std::string& Name);
	void ReleaseCBuffer(const std::string& Name);

public:
	HRESULT Initialize();

public:
	//픽셀쉐이더 생성 및 찾기 함수 
	bool LoadPixelShader(const std::string& Name, const char* EntryName, const TCHAR* FileName);
	const FMaterialPixelShader* FindPixelShader(const std::string& Name);

private:
	void Free();
};
END
