#pragma once
#include <Engine/CAsset.h>
#include <vector>

/*
* 메쉬는
* 정점(버텍스) 와 인덱스(정점을 어떻게 그릴 것인지) 버퍼들을 만들고,
* 
* 정면부분 LED 부분
* 안보여지는 부분을 CASE 부분이라고 한다.
* 
* 뒷면이라도 정점은 만들어야 한다.!
* 
* 이 메쉬 타입을 만들어서 이를 Shared Point를 만들어서 관리할 것이다.
*/

BEGIN(Engine)
class CMaterial;
END

BEGIN(Engine)

// 용도 : 정점 버퍼와 인덱스 버퍼를 관리하기 위함이다.

typedef struct _tagFMeshSlot
{
public:
	// 각 좌표의 정점은 여러 텍스처가 공유하기 어렵지만, 
	FIndexBuffer m_IndexBuffer;
	CSharedPtr<CMaterial> Material;
	

}FMeshSlot;

class CMesh abstract : public CAsset
{
public:
	CMesh();
	virtual ~CMesh();

protected:
	// 정점 버퍼
	Engine::FVertexBuffer m_VertexBuffer;

	// 삼각형으로 그릴지 점으로 그릴지 선택하는 설정 값
	D3D11_PRIMITIVE_TOPOLOGY m_Primitive;
	std::vector<_tagFMeshSlot*> m_MeshSlot;


public:
	int GetSlotCount() const
	{
		return static_cast<int>(m_MeshSlot.size());
	}

	const FMeshSlot* GetSlot(int SlotIndex) const
	{
		return m_MeshSlot[SlotIndex];
	}

public:
	/// <summary>
	/// 메쉬를 만들기 위한 함수
	/// </summary>
	/// <param name="_pVertexData">정점 메모리의 주소</param>
	/// <param name="_iSize">정점 정보의 크기</param>
	/// <param name="_iCount">정점 정보의 갯수</param>
	/// <param name="_eVertexUsage">정점 메모리의 사용용도</param>
	/// <param name="_Primitiv">어떻게 그릴 것인지</param>
	/// <param name="_IndexData">인덱스 메모리의 주소</param>
	/// <param name="_IndexSize">인덱스 메모리의 크기</param>
	/// <param name="_IndexCount">인덱스 정보의 갯수</param>
	/// <param name="_Fmt">포멧방식</param>
	/// <param name="_IndexUsage">인덱스 사용 용도</param>
	/// <returns></returns>
	BOOL CreateMesh(void* _pVertexData, INT _iSize, INT _iCount, D3D11_USAGE _eVertexUsage
		, D3D11_PRIMITIVE_TOPOLOGY _Primitiv, void* _IndexData = nullptr, INT _IndexSize = 0, INT _IndexCount = 0
		, DXGI_FORMAT _Fmt = DXGI_FORMAT_UNKNOWN, D3D11_USAGE _IndexUsage = D3D11_USAGE_DEFAULT);

public:
	BOOL CreateBuffer(ID3D11Buffer** _Buffer, D3D11_BIND_FLAG _Flag, void* _Data, INT _Size, INT _Count, D3D11_USAGE _Usage);
	void Render();
	void Render(int SlotIndex);
};
END

