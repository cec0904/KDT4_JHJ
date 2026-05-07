#include "pch.h"
#include "CShaderManager.h"
#include "CColorMeshShader.h"
#include "CFrameMeshShader.h"
#include "CConstantBuffer.h"

USINGNAMESPACE(Engine)

IMPLEMENT_SINGLETON(CShaderManager)

CShaderManager::CShaderManager()
{
}

CShaderManager::~CShaderManager()
{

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

	//우리가 사용할 상수버퍼도 만들어둔다. 
	if (CreateContantBuffer("Transform", sizeof(FTransformBufferInfo), 0, ENUMCLASS(ShaderType::Vertex)) == FALSE)
	{
		ERR_MSG_BOX("상수 버퍼 만들기에 실패했습니다!");

		return E_FAIL;
	}

	//충돌체에 사용할 상수버퍼 
	CreateContantBuffer("Collider", sizeof(FColliderCBufferInfo), 1, ENUMCLASS(ShaderType::Pixel));


	OutputDebugStringW(L"----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- \r ");
	OutputDebugStringW(L"                                                                    ColorMeshShader Manager Initialize() Sucess! \r ");
	OutputDebugStringW(L"----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- \r ");

	return S_OK;
}