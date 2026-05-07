#pragma once
#include "CSharedPtr.h"
#include "CShader.h"



BEGIN(Engine)
class CConstantBuffer;
class CShaderManager
{
	DECLARE_SINGLETON(CShaderManager)

private:
	CShaderManager();
	virtual ~CShaderManager();

private:
	std::unordered_map<std::string, CSharedPtr<CShader>> m_ShaderMap;
	std::unordered_map<std::string, CSharedPtr<CConstantBuffer>> m_CBufferMap;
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
};
END
