#include "pch.h"
#include "CAnimation2DCBuffer.h"

USINGNAMESPACE(Engine)

CAnimation2DCBuffer::CAnimation2DCBuffer()
{
	mData.AnimEnable = 0;
	mData.AnimFlip = 0;
}

CAnimation2DCBuffer::CAnimation2DCBuffer(const CAnimation2DCBuffer& Data)
	: CConstantBufferData(Data)
	, mData(Data.mData)
{
}

CAnimation2DCBuffer::CAnimation2DCBuffer(CAnimation2DCBuffer&& Data)
	: CConstantBufferData(Data)
	, mData(Data.mData)
{
}

CAnimation2DCBuffer::~CAnimation2DCBuffer()
{
}

BOOL CAnimation2DCBuffer::Init()
{
	SetConstantBuffer("Animation2D");

	return TRUE;
}

void CAnimation2DCBuffer::UpdateBuffer()
{
	m_Buffer->Update(&mData);
}

CAnimation2DCBuffer* CAnimation2DCBuffer::Clone()
{
	return new CAnimation2DCBuffer(*this);
}