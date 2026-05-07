#include "pch.h"
#include "CShaderManager.h"
#include "CColorMeshShader.h"
#include "CFrameMeshShader.h"
#include "CStaticMeshShader.h"
#include "CSpriteShader.h"
#include "CConstantBuffer.h"
#include "CUIShader.h"

#include "CDevice.h"

USINGNAMESPACE(Engine)

IMPLEMENT_SINGLETON(CShaderManager)

CShaderManager::CShaderManager()
{
}

CShaderManager::~CShaderManager()
{
	CShaderManager::Free();
}


CShader* CShaderManager::FindShader(const std::string& Name)
{
	auto iter = m_ShaderMap.find(Name);

	if (iter == m_ShaderMap.end())
	{
		return nullptr;
	}

	return (CShader*)iter->second.Get();
}

void CShaderManager::ReleaseShader(const std::string& Name)
{
	auto iter = m_ShaderMap.find(Name);

	if (iter != m_ShaderMap.end())
	{
		m_ShaderMap.erase(iter);
	}
}

bool CShaderManager::CreateContantBuffer(const std::string& Name, int Size, int Register, int ShaderBufferType)
{
	CConstantBuffer* CBuffer = FindCBuffer(Name);

	if (CBuffer)
	{
		return true;
	}

	CBuffer = new CConstantBuffer;

	if (!CBuffer->Init(Size, Register, ShaderBufferType))
	{
		//Safe_Delete(CBuffer);
		SAFE_DELETE(CBuffer);
		return false;
	}

	m_CBufferMap.insert(std::make_pair(Name, CBuffer));
	return true;
}

CConstantBuffer* CShaderManager::FindCBuffer(const std::string& Name)
{
	auto iter = m_CBufferMap.find(Name);

	if (iter == m_CBufferMap.end())
	{
		return nullptr;
	}

	return (CConstantBuffer*)iter->second.Get();
}

void CShaderManager::ReleaseCBuffer(const std::string& Name)
{
	auto iter = m_CBufferMap.find(Name);

	if (iter != m_CBufferMap.end())
	{
		m_CBufferMap.erase(iter);
	}
}

HRESULT CShaderManager::Initialize()
{
	if (CShaderManager::CreateShader<CColorMeshShader>("ColorMeshShader") == FALSE)
	{
		ERR_MSG_BOX("ColorMeshShader 쉐이더 만들기에 실패했습니다.");

		return E_FAIL;
	}

	if (CShaderManager::CreateShader<CFrameMeshShader>("FrameMeshShader") == FALSE)
	{
		ERR_MSG_BOX("FrameMeshShader 쉐이더 만들기에 실패했습니다.");

		return E_FAIL;
	}

	if (CShaderManager::CreateShader<CStaticMeshShader>("StaticMeshShader") == FALSE)
	{
		ERR_MSG_BOX("StaticMeshShader 쉐이더 만들기에 실패했습니다.");

		return E_FAIL;
	}

	if (CShaderManager::CreateShader<CSpriteShader>("SpriteShader") == FALSE)
	{
		ERR_MSG_BOX("SpriteShader 쉐이더 만들기에 실패했습니다.");

		return E_FAIL;
	}

	if (CShaderManager::CreateShader<CUIShader>("UIShader") == FALSE)
	{
		ERR_MSG_BOX("UIShader 쉐이더 만들기에 실패했습니다.");

		return E_FAIL;
	}

	// 전용 픽셀쉐이더만 먼저 만들어둔다.
	if (!LoadPixelShader("DefaultMaterialShader", "DefaultMaterialPS", TEXT("Mesh.hlsl")))
	{
		ERR_MSG_BOX("픽셀 쉐이더 로드 실패");

		return E_FAIL;
	}


	//우리가 사용할 상수버퍼도 만들어둔다. 
	if (CreateContantBuffer("Transform", sizeof(FTransformBufferInfo), 0, ENUMCLASS(ShaderType::Vertex)) == FALSE)
	{
		ERR_MSG_BOX("Transform 상수 버퍼 만들기에 실패했습니다!");

		return E_FAIL;
	}

	//머티리얼 용 상수버퍼  
	if (CreateContantBuffer("Material", sizeof(FMaterialCBufferInfo), 1, ENUMCLASS(ShaderType::Pixel)) == FALSE)
	{
		ERR_MSG_BOX("Material 상수 버퍼 만들기에 실패했습니다!");

		return E_FAIL;
	}

	//애니메이션용 상수버퍼  
	if (CreateContantBuffer("Animation2D", sizeof(FAnimation2DBufferInfo), 2, ENUMCLASS(ShaderType::Vertex)) == FALSE)
	{
		ERR_MSG_BOX("Animation2D 상수 버퍼 만들기에 실패했습니다!");

		return E_FAIL;
	}

	//스프라이트 전용 상수버퍼
	if (CreateContantBuffer("Sprite", sizeof(FSpriteCBufferInfo), 3, ENUMCLASS(ShaderType::Pixel)) == FALSE)
	{
		ERR_MSG_BOX("Sprite 상수 버퍼 만들기에 실패했습니다!");

		return E_FAIL;
	}

	//UI용 상수버퍼
	if (CreateContantBuffer("UI", sizeof(FUICBufferInfo), 3, ENUMCLASS(ShaderType::Vertex) | ENUMCLASS(ShaderType::Pixel)) == FALSE)
	{
		ERR_MSG_BOX("UI 상수 버퍼 만들기에 실패했습니다!");

		return E_FAIL;
	}

	//충돌체에 사용할 상수버퍼 
	if (CreateContantBuffer("Collider", sizeof(FColliderCBufferInfo), 4, ENUMCLASS(ShaderType::Pixel)) == FALSE)
	{
		ERR_MSG_BOX("Collider 상수 버퍼 만들기에 실패했습니다!");

		return E_FAIL;
	}


	OutputDebugStringW(L"----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- \r ");
	OutputDebugStringW(L"                                                                    ColorMeshShader Manager Initialize() Sucess! \r ");
	OutputDebugStringW(L"----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- \r ");

	return S_OK;
}

bool CShaderManager::LoadPixelShader(const std::string& Name, const char* EntryName, const TCHAR* FileName)
{
	if (FindPixelShader(Name))
	{
		return true;
	}

	//최종 경로가 나온다.
	TCHAR FullPath[MAX_PATH] = {};
	lstrcpy(FullPath, TEXT("../Bin/Shader/"));
	lstrcat(FullPath, FileName);

	//컴파일 했는데 에러가나면 여기에 들어올것이다. 
	ID3DBlob* ErrorBlob = nullptr;

	unsigned int Flag = 0;
#ifdef _DEBUG
	Flag = D3DCOMPILE_DEBUG;
#endif // _DEBUG

	FMaterialPixelShader* mps = new FMaterialPixelShader;

	if (FAILED(D3DCompileFromFile(FullPath, nullptr, D3D_COMPILE_STANDARD_FILE_INCLUDE, EntryName, "ps_5_0", Flag, 0, &mps->Blob, &ErrorBlob)))
	{
#ifdef _DEBUG
		char ErrorText[512] = {};
		strcpy_s(ErrorText, (const char*)ErrorBlob->GetBufferPointer());
		strcat_s(ErrorText, "\n");
		OutputDebugStringA(ErrorText);
#endif // _DEBUG

		return false;
	}

	//컴파일이 성공했다. 
	//성공했다면 쉐이더 객체 만들어야한다. 
	if (FAILED(CDevice::Get_Instance()->Get_Device()->CreatePixelShader(mps->Blob->GetBufferPointer(), mps->Blob->GetBufferSize(), nullptr, &mps->PS)))
	{
		return false;
	}

	mPixelShaderMap.insert(std::make_pair(Name, mps));

	return true;
}

const FMaterialPixelShader* CShaderManager::FindPixelShader(const std::string& Name)
{
	auto iter = mPixelShaderMap.find(Name);

	if (iter == mPixelShaderMap.end())
	{
		return nullptr;
	}

	return iter->second;
}

void CShaderManager::Free()
{
	auto iter = mPixelShaderMap.begin();
	auto iterEnd = mPixelShaderMap.end();

	for (; iter != iterEnd; ++iter)
	{
		SAFE_DELETE(iter->second);
	}
}
