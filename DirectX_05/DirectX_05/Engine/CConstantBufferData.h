#pragma once
#include "CConstantBuffer.h"

BEGIN(Engine)
class CConstantBufferData abstract
{
public:
	CConstantBufferData();
	CConstantBufferData(const CConstantBufferData& Data);
	CConstantBufferData(const CConstantBufferData&& Data) noexcept;

	virtual ~CConstantBufferData();

protected:
	Engine::CSharedPtr<CConstantBuffer> m_Buffer = nullptr;

protected:
	void SetConstantBuffer(const std::string& Name);

public:
	virtual BOOL Init() PURE;
	virtual void UpdateBuffer() PURE;

	virtual CConstantBufferData* Clone() PURE;
};
END

