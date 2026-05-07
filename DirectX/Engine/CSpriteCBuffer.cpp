#include "pch.h"
#include "CSpriteCBuffer.h"

USINGNAMESPACE(Engine)

CSpriteCBuffer::CSpriteCBuffer()
{
	mData.Tint = FVector4D::White;
}

CSpriteCBuffer::CSpriteCBuffer(const CSpriteCBuffer& Data)
	: CConstantBufferData(Data)
	, mData(Data.mData)
{
}

CSpriteCBuffer::CSpriteCBuffer(CSpriteCBuffer&& Data)
	: CConstantBufferData(Data)
	, mData(Data.mData)
{
}

CSpriteCBuffer::~CSpriteCBuffer()
{
}

BOOL CSpriteCBuffer::Init()
{
	//
	SetConstantBuffer("Sprite");

	return true;
}

void CSpriteCBuffer::UpdateBuffer()
{
	m_Buffer->Update(&mData);
}

CSpriteCBuffer* CSpriteCBuffer::Clone()
{
	return new CSpriteCBuffer(*this);
}
