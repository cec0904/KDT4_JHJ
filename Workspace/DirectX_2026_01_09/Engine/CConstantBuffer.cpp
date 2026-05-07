#include "pch.h"
#include "CConstantBuffer.h"
#include "CDevice.h"

USINGNAMESPACE(Engine)

CConstantBuffer::CConstantBuffer()
{

}

CConstantBuffer::~CConstantBuffer()
{

}

BOOL CConstantBuffer::Init(INT Size, INT Register, INT ShaderBufferType)
{
	m_Size = Size;

	m_Register = Register;

	m_ShaderBufferType = ShaderBufferType;


	// 버퍼 만들기
	D3D11_BUFFER_DESC Desc;
	ZeroMemory(&Desc, sizeof(D3D11_BUFFER_DESC));

	// 상수버퍼는 정보갱신이 많기 때문에 Dynamic으로 만들어 준다.
	// 예를 들어서 플레이어 이동 할 때마다 갱신이 일어나기 떄문에...
	Desc.Usage = D3D11_USAGE_DYNAMIC;
	// 버퍼의 크기
	Desc.ByteWidth = Size;
	// 상수 버퍼로 사용하겠다고 바인딩 한다.
	Desc.BindFlags = D3D11_BIND_FLAG::D3D11_BIND_CONSTANT_BUFFER;
	// CPU에서 상수버퍼에 값을 쓰겠다고 정의한다.
	Desc.CPUAccessFlags = D3D11_CPU_ACCESS_FLAG::D3D11_CPU_ACCESS_WRITE;

	if (FAILED(CDevice::Get_Instance()->Get_Device()->CreateBuffer(&Desc, nullptr, m_Buffer.GetAddressOf())))
	{
		return FALSE;
	}

	return TRUE;
}

// 상수버퍼에 들어갈 데이터 정보가 들어올 것이다.
void CConstantBuffer::Update(void* Data)
{
	// Map : CPU가 GPU를 사용하기 위해서 잠금처리 하는 것이다.
	// 이전에 있던 메모리 덮어씌우겠다.
	// D3D11_MAP::D3D11_MAP_WRITE_DISCARD: 기존의 데이터를 무시하고 새로 쓴다.
	// 버퍼안에 있는 데이터를 저장하기 위한 주소를 담는 구조체
	D3D11_MAPPED_SUBRESOURCE Map;
	ZeroMemory(&Map, sizeof(D3D11_MAPPED_SUBRESOURCE));

	// (lock)
	CONTEXT->Map(m_Buffer.Get(), 0, D3D11_MAP::D3D11_MAP_WRITE_DISCARD, 0, &Map);
	::memcpy(Map.pData, Data, m_Size);
	// MAP을 사용했으면 반드시 UnMap을 해줘야 한다. (unlock)
	CONTEXT->Unmap(m_Buffer.Get(), 0);

	// 위에서는 GPU 메모리 공간에 우리가 계산한 데이터를 넣어준 것이다.
	// ShaderType
	// ENUMCLASS
	// 이제는 지정된 Shader에 상수버퍼의 데이터를 넘겨줘야한다.

	//if (m_ShaderBufferType & static_cast<int>(ShaderType::Vertex))

	// 정점
	if (m_ShaderBufferType & ENUMCLASS(ShaderType::Vertex))
	{
		CONTEXT->VSSetConstantBuffers(m_Register, 1, m_Buffer.GetAddressOf());
	}

	// 픽셀
	if (m_ShaderBufferType & ENUMCLASS(ShaderType::Pixel))
	{
		CONTEXT->PSSetConstantBuffers(m_Register, 1, m_Buffer.GetAddressOf());
	}

	// 헐
	if (m_ShaderBufferType & ENUMCLASS(ShaderType::Hull))
	{
		CONTEXT->HSSetConstantBuffers(m_Register, 1, m_Buffer.GetAddressOf());
	}

	//도메인
	if (m_ShaderBufferType & ENUMCLASS(ShaderType::Domain))
	{
		CONTEXT->DSSetConstantBuffers(m_Register, 1, m_Buffer.GetAddressOf());
	}

	// 지오메트리
	if (m_ShaderBufferType & ENUMCLASS(ShaderType::Geometry))
	{
		CONTEXT->GSSetConstantBuffers(m_Register, 1, m_Buffer.GetAddressOf());
	}

	// 지오메트리
	if (m_ShaderBufferType & ENUMCLASS(ShaderType::Compute))
	{
		CONTEXT->CSSetConstantBuffers(m_Register, 1, m_Buffer.GetAddressOf());
	}
}
