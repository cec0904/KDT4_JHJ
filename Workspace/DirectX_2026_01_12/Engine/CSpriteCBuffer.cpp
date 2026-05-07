#include "pch.h"
#include "CSpriteCBuffer.h"

USINGNAMESPACE(Engine)

CSpriteCBuffer::CSpriteCBuffer()
{
	mData.Tint = FVector4D::White;

	// [추가] 초기화 필수! 안 하면 화면이 안 나옵니다.
	mData.CropArea = FVector4D(0.f, 0.f, 0.f, 0.f);
	mData.UseCrop = 0; // 0: 사용 안 함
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
