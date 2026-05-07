#include "pch.h"
#include "CUICBuffer.h"


USINGNAMESPACE(Engine)
CUICBuffer::CUICBuffer()
{
	mData.BrushTint = FVector4D::White;
	mData.BrushAnimEnable = 0;
}

CUICBuffer::CUICBuffer(const CUICBuffer& Data)
	: CConstantBufferData(Data),
	mData(Data.mData)
{
}

CUICBuffer::CUICBuffer(CUICBuffer&& Data)
	: CConstantBufferData(Data),
	mData(Data.mData)
{
}

CUICBuffer::~CUICBuffer()
{
}

BOOL CUICBuffer::Init()
{
	SetConstantBuffer("UI");

	return true;
}

void CUICBuffer::UpdateBuffer()
{
	m_Buffer->Update(&mData);
}

CUICBuffer* CUICBuffer::Clone()
{
	return new CUICBuffer(*this);
}