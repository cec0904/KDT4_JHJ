#include "pch.h"
#include "CMesh.h"

#include "CAssetManager.h"

#include "CDevice.h"
#include "CMaterial.h"

#include "CMaterialManager.h"

#include "Engine_Macro.h"

USINGNAMESPACE(Engine)

CMesh::CMesh()
    :m_Primitive(D3D_PRIMITIVE_TOPOLOGY::D3D11_PRIMITIVE_TOPOLOGY_UNDEFINED)
{
    mAssetType = EAssetType::Mesh;
}

CMesh::~CMesh()
{
    for (auto& Ptr : m_MeshSlot)
    {
        //Safe_Delete(Ptr);
        SAFE_DELETE(Ptr);
    }
    m_MeshSlot.clear();
}

BOOL CMesh::CreateMesh(void* _pVertexData, INT _iSize, INT _iCount, D3D11_USAGE _eVertexUsage
    , D3D11_PRIMITIVE_TOPOLOGY _Primitiv, void* _IndexData, INT _IndexSize, INT _IndexCount
    , DXGI_FORMAT _Fmt, D3D11_USAGE _IndexUsage)
{
    // 한 정점의 크기
    m_VertexBuffer.m_Size = _iSize;
    // 총 정점의 갯수
    m_VertexBuffer.m_Count = _iCount;
    // 초기 정점의 데이터 메모리 블록에 대한 주소(전체 데이터의 바이트 크기)
    // (새로 할당함)
    m_VertexBuffer.m_Data = new char[_iSize * _iCount];
    //해당 정점의 데이터를 메모리 공간을 할당받은 m_VertexBuffer.m_Data에 복사
    ::memcpy(m_VertexBuffer.m_Data, _pVertexData, (_iSize * _iCount));

    //정점 버퍼 만들기 
    if (!CreateBuffer(m_VertexBuffer.m_Buffer.GetAddressOf(), D3D11_BIND_VERTEX_BUFFER, _pVertexData, _iSize, _iCount, _eVertexUsage))
    {
        return FALSE;
    }
    // 어떻게 그릴 것인지...
    m_Primitive = _Primitiv;

    //인덱스 버퍼 만들기 
    if (nullptr != _IndexData)
    {
        // 인덱스 버퍼 할당
        FMeshSlot* Slot = new FMeshSlot;
        // 인덱스 버퍼의 사이즈
        Slot->m_IndexBuffer.m_Size = _IndexSize;
        // 인덱스 버퍼의 갯수
        Slot->m_IndexBuffer.m_Count = _IndexCount;
        // 인덱스 데이터가 어떤 크기로 저장되어있는 지 알려주는 정보
        Slot->m_IndexBuffer.m_Fmt = _Fmt;
        // 해당 인덱스의 데이터를 메모리 공간을 할당받은 m_IndexBuffer.m_Data에 복사
        Slot->m_IndexBuffer.m_Data = new char[_IndexSize * _IndexCount];
        //해당 인덱스의 데이터를 메모리 공간을 할당받은 m_IndexBuffer.m_Data에 복사
        ::memcpy(Slot->m_IndexBuffer.m_Data, _IndexData, (_IndexSize * _IndexCount));

        if (!CreateBuffer(Slot->m_IndexBuffer.m_Buffer.GetAddressOf(), D3D11_BIND_INDEX_BUFFER, _IndexData, _IndexSize, _IndexCount, _IndexUsage))
        {
            //Safe_Delete(Slot);
            SAFE_DELETE(Slot);
            return FALSE;
        }

        Slot->Material = CAssetManager::Get_Instance()->Get_MaterialManger()->FindMaterial("DefaultMaterial");

        m_MeshSlot.push_back(Slot);
    }

    return TRUE;
}


BOOL CMesh::CreateBuffer(ID3D11Buffer** _Buffer, D3D11_BIND_FLAG _Flag, void* _Data, INT _Size, INT _Count, D3D11_USAGE _Usage)
{
    D3D11_BUFFER_DESC BufferDesc;
    ZeroMemory(&BufferDesc, sizeof(D3D11_BUFFER_DESC));

    BufferDesc.ByteWidth = (_Size * _Count);

    // 누락되었던 필수 설정
    BufferDesc.BindFlags = _Flag;       // 정점/인덱스 버퍼 용도 지정
    BufferDesc.Usage = _Usage;          // 사용 방식 지정
 
    // 동적/스테이징 처리
   /* if (_Usage == D3D11_USAGE_DYNAMIC)
    {
        BufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
    }
    else if (_Usage == D3D11_USAGE_STAGING)
    {
        BufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE | D3D11_CPU_ACCESS_READ;
    }
    else if (_Usage == D3D11_USAGE_DEFAULT)
    {
        BufferDesc.CPUAccessFlags = 0;
    }*/

    switch (_Usage)
    {
        //GPU가 읽고 쓰는 일반적인 리소스
    case D3D11_USAGE_DEFAULT:
    {
        BufferDesc.CPUAccessFlags = 0; // CPU가 직접 읽거나 쓸 수 없음.
    }
        break;
        // 생성 시 한 번 초기화 후 절대 수정하지 않는 리소스
    case D3D11_USAGE_IMMUTABLE:
    {
        BufferDesc.CPUAccessFlags = 0; // CPU가 직접 읽거나 쓸 수 없음.
    }
        break;
        // CPU가 자주 업데이트하고, GPU가 읽는 리소스
    case D3D11_USAGE_DYNAMIC:
    {
        BufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE; // 쓰기 허용
    }
        break;
        // CPU <-> GPU 간 데이터 전송을 위한 임시 리소스 경우
    case D3D11_USAGE_STAGING:
    {
        BufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE | D3D11_CPU_ACCESS_READ; // 읽기 쓰기, 허용
    }
        break;
    default:
    {
        ERR_MSG_BOX("D3D11_USAGE를 확인하세요!");
    }
        break;
    }

    D3D11_SUBRESOURCE_DATA BufferData;
    ZeroMemory(&BufferData, sizeof(D3D11_SUBRESOURCE_DATA));

    BufferData.pSysMem = _Data;

    HRESULT hr = DEVICE->CreateBuffer(&BufferDesc, &BufferData, _Buffer);
    if (FAILED(hr))
    {
        return FALSE;
    }
    return TRUE;
}
void CMesh::Render()
{
    // 그려줄 도형 타입을 지정해준다. 
    CDevice::Get_Instance()->Get_Context()->IASetPrimitiveTopology(m_Primitive);

    //버텍스 버퍼 셋팅 해준다. 
    UINT stride = m_VertexBuffer.m_Size;
    UINT Offset = 0;
    CDevice::Get_Instance()->Get_Context()->IASetVertexBuffers(0, 1, m_VertexBuffer.m_Buffer.GetAddressOf(), &stride, &Offset);

    //인덱스 버퍼 유무 판단 
    size_t SlotSize = m_MeshSlot.size();

    if (SlotSize > 0)
    {
        for (size_t i = 0; i < SlotSize; ++i)
        {
            CONTEXT->IASetIndexBuffer(m_MeshSlot[i]->m_IndexBuffer.m_Buffer.Get(), m_MeshSlot[i]->m_IndexBuffer.m_Fmt, 0);

            //인덱스 참고하여 화면에 도형을 그린다. 
            // 인덱스 갯수, 인덱스 위치, 버텍스의 시작 위치 
            CONTEXT->DrawIndexed(m_MeshSlot[i]->m_IndexBuffer.m_Count, 0, 0);
        }
    }
    else
    {
        // 인덱스 버퍼가 없으므로 그냥 그려줄것이다. 
        CONTEXT->IASetIndexBuffer(nullptr, DXGI_FORMAT_UNKNOWN, 0);
        CONTEXT->Draw(m_VertexBuffer.m_Count, 0);
    }
}

void CMesh::Render(int SlotIndex)
{
    // 그려줄 도형 타입을 지정해준다. 
    CONTEXT->IASetPrimitiveTopology(m_Primitive);

    //버텍스 버퍼 셋팅 해준다. 
    UINT stride = m_VertexBuffer.m_Size;
    UINT Offset = 0;
    CONTEXT->IASetVertexBuffers(0, 1, m_VertexBuffer.m_Buffer.GetAddressOf(), &stride, &Offset);

    //인덱스 버퍼 유무 판단 
    size_t SlotSize = m_MeshSlot.size();

    if (SlotSize > 0)
    {
        CONTEXT->IASetIndexBuffer(m_MeshSlot[SlotIndex]->m_IndexBuffer.m_Buffer.Get(), m_MeshSlot[SlotIndex]->m_IndexBuffer.m_Fmt, 0);

        //인덱스 참고하여 화면에 도형을 그린다. 
        // 인덱스 갯수, 인덱스 위치, 버텍스의 시작 위치 
        CONTEXT->DrawIndexed(m_MeshSlot[SlotIndex]->m_IndexBuffer.m_Count, 0, 0);
    }
    else
    {
        // 인덱스 버퍼가 없으므로 그냥 그려줄것이다. 
        CONTEXT->IASetIndexBuffer(nullptr, DXGI_FORMAT_UNKNOWN, 0);
        //정점만 출력해라!
        CONTEXT->Draw(m_VertexBuffer.m_Count, 0);
    }
}
