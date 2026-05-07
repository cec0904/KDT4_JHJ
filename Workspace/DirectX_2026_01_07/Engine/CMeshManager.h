#pragma once
#include "Engine_Defines.h"
#include "CStaticMesh.h"
#include <unordered_map>

BEGIN(Engine)
class CMesh;
END

BEGIN(Engine)
class CMeshManager
{
	friend class CAssetManager;
public:
	CMeshManager();
	virtual ~CMeshManager();

public:
	HRESULT Init();

public:
	BOOL CreateMesh(const std::string& _Name, void* _pVertexData, INT _iSize, INT _iCount, D3D11_USAGE _eVertexUsage
		, D3D11_PRIMITIVE_TOPOLOGY _Primitiv, void* _IndexData = nullptr, INT _IndexSize = 0, INT _IndexCount = 0
		, DXGI_FORMAT _Fmt = DXGI_FORMAT_UNKNOWN, D3D11_USAGE _IndexUsage = D3D11_USAGE_DEFAULT);

	CMesh* FindMesh(const std::string& _Name);

	void ReleaseMesh(class CAsset* Mesh);

private:
	std::unordered_map<std::string, CSharedPtr<CMesh>> m_MeshMap;
};
END

