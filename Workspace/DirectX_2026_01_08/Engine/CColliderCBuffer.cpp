#include "pch.h"
#include "CColliderCBuffer.h"

USINGNAMESPACE(Engine);

CColliderCBuffer::CColliderCBuffer()
	:CConstantBufferData()
	,mData()
{
}
CColliderCBuffer::CColliderCBuffer(const CColliderCBuffer& Data)
	:CConstantBufferData(Data),
	mData(Data.mData)
{
}
CColliderCBuffer::CColliderCBuffer(CColliderCBuffer&& Data)
	:CConstantBufferData(Data),
	mData(Data.mData)
{
}
CColliderCBuffer::~CColliderCBuffer()
{

}

BOOL CColliderCBuffer::Init()
{
	SetConstantBuffer("Collider");

	return true;
}
void CColliderCBuffer::UpdateBuffer()
{
	m_Buffer->Update(&mData);
}

CColliderCBuffer* CColliderCBuffer::Clone()
{
	return new CColliderCBuffer(*this);
}