#include "pch.h"
#include "CMaterialCBuffer.h"

USINGNAMESPACE(Engine)

CMaterialCBuffer::CMaterialCBuffer()
	: CConstantBufferData()
	, mData()
{
	mData.Opacity = 1.0f;
	mData.BaseColor = FVector4D::White;
}

CMaterialCBuffer::CMaterialCBuffer(const CMaterialCBuffer& Data)
	: CConstantBufferData(Data)
	, mData(Data.mData)
{

}

CMaterialCBuffer::CMaterialCBuffer(CMaterialCBuffer&& Data)
	: CConstantBufferData(Data)
	, mData(Data.mData)
{

}

CMaterialCBuffer::~CMaterialCBuffer()
{

}

BOOL CMaterialCBuffer::Init()
{
	SetConstantBuffer("Material");

	return TRUE;
}

void CMaterialCBuffer::UpdateBuffer()
{
	m_Buffer->Update(&mData);
}

CMaterialCBuffer* CMaterialCBuffer::Clone()
{
	return new CMaterialCBuffer(*this);
}
