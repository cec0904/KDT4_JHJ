#pragma once
#include "CObject.h"
#include "Engine_CBufferContainer.h"

BEGIN(Engine)
class CConstantBuffer : public CObject
{
	friend class CShaderManager;

private:
	CConstantBuffer();
	virtual ~CConstantBuffer();

private:
	ComPtr<ID3D11Buffer> m_Buffer = nullptr;

	INT m_Size = 0;
	INT m_Register = 0;
	INT m_ShaderBufferType = 0;

public:
	BOOL Init(INT Size, INT Register, INT ShaderBufferType);
	void Update(void* Data);
};
END

