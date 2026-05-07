#include "pch.h"
#include "CTransformCBuffer.h"

USINGNAMESPACE(Engine)

CTransformCBuffer::CTransformCBuffer()
	: CConstantBufferData()
	, m_Data()
{

}

CTransformCBuffer::CTransformCBuffer(const CTransformCBuffer& Data)
	: CConstantBufferData(Data)
	, m_Data(Data.m_Data)
{

}

CTransformCBuffer::CTransformCBuffer(const CTransformCBuffer&& Data) noexcept
	: CConstantBufferData(Data)
	, m_Data(Data.m_Data)
{

}

CTransformCBuffer::~CTransformCBuffer()
{

}

BOOL CTransformCBuffer::Init()
{
	SetConstantBuffer("Transform");

	return TRUE;
}

void CTransformCBuffer::UpdateBuffer()
{
	m_Data.gmatWV = m_Data.gmatWorld * m_Data.gmatView;
	m_Data.gmatWVP = m_Data.gmatWorld * m_Data.gmatView * m_Data.gmatProj;

	// C++에서 DX로 보내줄 때 전치해서 보내줘야한다.
	// C++에서 우리가 작성한 행렬은 가로 기준으로 작성했다.
	// 쉐이더에서는 행렬을 읽을 때 세로로 데이터를 읽는다.
	// 그래서 쉐이더에서도 우리가 사용하기 쉽게 전치로 바꿔줘서 보내준다.

	m_Data.gmatWorld.Transpose();
	m_Data.gmatView.Transpose();
	m_Data.gmatProj.Transpose();
	m_Data.gmatWV.Transpose();
	m_Data.gmatWVP.Transpose();

	m_Buffer->Update(&m_Data);

}

CTransformCBuffer* CTransformCBuffer::Clone()
{
	return new CTransformCBuffer(*this);
}
