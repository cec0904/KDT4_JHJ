#include "pch.h"
#include "CConstantBufferData.h"
#include "CShaderManager.h"

USINGNAMESPACE(Engine)

CConstantBufferData::CConstantBufferData()
{

}

CConstantBufferData::CConstantBufferData(const CConstantBufferData& Data)
{
	m_Buffer = Data.m_Buffer;
}

CConstantBufferData::CConstantBufferData(const CConstantBufferData&& Data) noexcept
{
	m_Buffer = Data.m_Buffer;
}

CConstantBufferData::~CConstantBufferData()
{

}

void CConstantBufferData::SetConstantBuffer(const std::string& Name)
{
	m_Buffer = CShaderManager::Get_Instance()->FindCBuffer(Name);
}
