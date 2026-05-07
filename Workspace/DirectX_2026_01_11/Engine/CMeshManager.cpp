#include "pch.h"
#include "CMeshManager.h"
#include "CMesh.h"
#include "Engine_Defines.h"
#include "CConstantBuffer.h"

USINGNAMESPACE(Engine)


CMeshManager::CMeshManager()
{

}

CMeshManager::~CMeshManager()
{

}

HRESULT CMeshManager::Init()
{
	//8개의 점을 만든다.(육면체)
	FVertexColor BoxVtx[8] =
	{
		FVertexColor(-0.5f, 0.5f, -0.5f, 1.f, 0.f, 0.f, 1.f),	//0
		FVertexColor(0.5f, 0.5f, -0.5f, 0.f, 1.f, 0.f, 1.f),	//1
		FVertexColor(-0.5f, -0.5f, -0.5f, 0.f, 0.f, 1.f, 1.f),	//2
		FVertexColor(0.5f, -0.5f, -0.5f, 1.f, 1.f, 0.f, 1.f),	//3

		FVertexColor(-0.5f, 0.5f, 0.5f, 1.f, 0.f, 1.f, 1.f),	//4
		FVertexColor(0.5f, 0.5f, 0.5f, 0.f, 1.f, 1.f, 1.f),		//5
		FVertexColor(-0.5f, -0.5f, 0.5f, 1.f, 1.f, 1.f, 1.f),	//6
		FVertexColor(0.5f, -0.5f, 0.5f, 1.f, 0.f, 0.f, 1.f),	//7
	};
	
	USHORT BoxIdx[36] =
	{
		0, 1, 3,  0, 3, 2,
		1, 5, 7,  1, 7, 3,
		5, 4, 6,  5, 6, 7,
		4, 0, 2,  4 ,2, 6,
		4, 5, 1,  4, 1, 0,
		2, 3, 7,  2, 7, 6
	};

	if (!CreateMesh("Box", BoxVtx, sizeof(FVertexColor), 8, D3D11_USAGE_DEFAULT, D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST, BoxIdx, sizeof(USHORT), 36, DXGI_FORMAT_R16_UINT))
	{
		ERR_MSG_BOX("Box 생성에 실패했습니다.");

		return E_FAIL;
	}


	FVertexColor CenterRect[4] =
	{
		FVertexColor(-0.5f, 0.5f, 0.f, 1.f, 0.f, 0.f, 1.f),
		FVertexColor(0.5f, 0.5f, 0.f, 0.f, 1.f, 0.f, 1.f),
		FVertexColor(-0.5f, -0.5f, 0.f, 0.f, 0.f, 1.f, 1.f),
		FVertexColor(0.5f, -0.5f, 0.f,1.f, 1.f, 1.f, 1.f)
	};

	USHORT RectIdx[6] = { 0 , 1, 3, 0, 3, 2 };

	if (!CreateMesh("CenterRect", CenterRect, sizeof(FVertexColor), 4, D3D11_USAGE_DEFAULT, D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST, RectIdx, sizeof(USHORT), 6, DXGI_FORMAT_R16_UINT))
	{
		ERR_MSG_BOX("CenterRect 생성에 실패했습니다.");

		return E_FAIL;
	}

	//SpriteMesh
	FVertexTexture SpriteRect[4] =
	{
		//좌상
		FVertexTexture(0.f, 1.f, 0.f, 0.f, 0.f),
		//우상
		FVertexTexture(1.f, 1.f, 0.f, 1.f, 0.f),
		//좌하
		FVertexTexture(0.f, 0.f, 0.f, 0.f, 1.f),
		//우하 
		FVertexTexture(1.f, 0.f, 0.f, 1.f, 1.f)
	};

	if (!CreateMesh("SpriteRect", SpriteRect, sizeof(FVertexTexture), 4, D3D11_USAGE_DEFAULT, D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST, RectIdx, sizeof(unsigned short), 6, DXGI_FORMAT_R16_UINT))
	{
		ERR_MSG_BOX("SpriteRect 생성에 실패했습니다.");

		return E_FAIL;
	}

	// WireFrame
	FVector3D FrameCenterRect[4] =
	{
		FVector3D(-0.5f, 0.5f, 0.f),
		FVector3D(0.5f, 0.5f, 0.f),
		FVector3D(-0.5f, -0.5f, 0.f),
		FVector3D(0.5f, -0.5f, 0.f)
	};

	USHORT FrameRectIdx[5] = { 0, 1, 3, 2, 0};

	if (!CreateMesh("FrameCenterRect", FrameCenterRect, sizeof(FVector3D), 4, D3D11_USAGE_DEFAULT, D3D_PRIMITIVE_TOPOLOGY_LINESTRIP, FrameRectIdx, sizeof(USHORT), 5, DXGI_FORMAT_R16_UINT))
	{
		ERR_MSG_BOX("FrameCenterRect 생성에 실패했습니다.");

		return E_FAIL;
	}

	// 원 와이어 
	//정점 36개짜리 도형 => 원이라고 생각한다. 
	FVector3D Sphere2DPoint[37];

	for (int i = 0; i < 37; ++i)
	{
		float Angle = DirectX::XMConvertToRadians(i * 10.f);

		//지름이 1인 도형을 만들고 있기 때문에 
		//반지름을 0.5로 만들어 준것이다. 
		Sphere2DPoint[i].x = cosf(Angle) * 0.5f;
		Sphere2DPoint[i].y = sinf(Angle) * 0.5f;
	}

	if (!CreateMesh("FrameSphere2D", Sphere2DPoint, sizeof(FVector3D), 37, D3D11_USAGE_DEFAULT, D3D_PRIMITIVE_TOPOLOGY_LINESTRIP))
	{
		ERR_MSG_BOX("FrameSphere2D 생성에 실패했습니다.");

		return E_FAIL;
	}


	//Line 직선
	//Y방향 
	FVector3D LineUp[2] =
	{
		FVector3D(0.f, 0.f , 0.f),
		FVector3D(0.f, 1.f, 0.f)
	};

	if (!CreateMesh("LineUp2D", LineUp, sizeof(FVector3D), 2, D3D11_USAGE_DEFAULT, D3D_PRIMITIVE_TOPOLOGY_LINESTRIP))
	{
		return E_FAIL;
	}

	//X축방향 
	FVector3D LineRight[2] =
	{
		FVector3D(0.f, 0.f , 0.f),
		FVector3D(1.f, 0.f, 0.f)
	};

	if (!CreateMesh("LineRight2D", LineRight, sizeof(FVector3D), 2, D3D11_USAGE_DEFAULT, D3D_PRIMITIVE_TOPOLOGY_LINESTRIP))
	{
		return E_FAIL;
	}

	//텍스쳐를 그려주는 사각형 메시
	FVertexTexture CenterTexRect[4] =
	{
		//좌상
		FVertexTexture(-0.5f, 0.5f, 0.f, 0.f, 0.f),
		//우상
		FVertexTexture(0.5f, 0.5f, 0.f, 1.f, 0.f),
		//좌하
		FVertexTexture(-0.5f, -0.5f, 0.f, 0.f, 1.f),
		//우하 
		FVertexTexture(0.5f, -0.5f, 0.f, 1.f, 1.f)
	};

	USHORT TexRectIdx[6] = { 0 , 1, 3, 0, 3, 2 };

	if (!CreateMesh("CenterTexRect", CenterTexRect, sizeof(FVertexTexture), 4, D3D11_USAGE_DEFAULT, D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST, RectIdx, sizeof(unsigned short), 6, DXGI_FORMAT_R16_UINT))
	{
		return E_FAIL;
	}


	return S_OK;
}

// 1. Mesh를 만들기 위한 여러 매개변수들을 넣어준다.
BOOL CMeshManager::CreateMesh(const std::string& _Name, void* _pVertexData, INT _iSize, INT _iCount, D3D11_USAGE _eVertexUsage, D3D11_PRIMITIVE_TOPOLOGY _Primitiv, void* _IndexData, INT _IndexSize, INT _IndexCount, DXGI_FORMAT _Fmt, D3D11_USAGE _IndexUsage)
{
	//메쉬 찾아오기 
	//기존에 같은이름을 등록된 mesh가 있는지 검사한다. 
	CMesh* Mesh = FindMesh(_Name);

	if (Mesh)
	{
		return true;
	}

	//기존에 사용한 mesh가 없으면 새로 추가한다. 

	Mesh = new CStaticMesh;

	if (!Mesh->CreateMesh(_pVertexData, _iSize, _iCount, _eVertexUsage, _Primitiv, _IndexData, _IndexSize, _IndexCount, _Fmt, _IndexUsage))
	{
		//Safe_Delete(Mesh);
		SAFE_DELETE(Mesh);
		return false;
	}

	m_MeshMap.insert(std::make_pair(_Name, CSharedPtr<CMesh>(Mesh)));

	return true;
}

CMesh* CMeshManager::FindMesh(const std::string& _Name)
{
	std::unordered_map<std::string, Engine::CSharedPtr<CMesh>>::iterator iter = m_MeshMap.find(_Name);

	if (iter == m_MeshMap.end())
	{
		return nullptr;
	}

	return (CMesh*)iter->second.Get();
}

void CMeshManager::ReleaseMesh(class CAsset* Mesh)
{
	auto iter = m_MeshMap.find(Mesh->GetName());

	if (iter != m_MeshMap.end())
	{
		// 다른데서 사용하고 있을때 해당 에셋을 지우면 안되니까!
		if (iter->second->GetRefCount() == 1)
		{
			m_MeshMap.erase(iter);
		}
	}
}
