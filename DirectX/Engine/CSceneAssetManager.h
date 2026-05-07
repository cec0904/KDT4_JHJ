#pragma once
#include "Engine_Defines.h"

#include <unordered_map>

BEGIN(Engine)
class CScene;
class CAsset;
class CMesh;
class CTexture;
END

BEGIN(Engine)
class CSceneAssetManager
{
	friend class CScene;

private:
	CSceneAssetManager();
	virtual ~CSceneAssetManager();

private:
	CScene* mScene = nullptr;

private:
	// 관리할 에셋들
	std::unordered_map<std::string, CSharedPtr<CAsset>> mAssetMap;

public:
	bool Init();

#pragma region Mesh

	bool CreateMesh(const std::string& Name, void* VertexData, int Size, int Count, D3D11_USAGE VertexUsage, D3D11_PRIMITIVE_TOPOLOGY Primitiv, void* IndexData = nullptr, int IndexSize = 0, int IndexCount = 0, DXGI_FORMAT Fmt = DXGI_FORMAT_UNKNOWN, D3D11_USAGE IndexUsage = D3D11_USAGE_DEFAULT);

	CMesh* FindMesh(const std::string& Name);

#pragma endregion Mesh

#pragma region Texture
	bool LoadTexture(const std::string& Name, const TCHAR* FileName);
	bool LoadTextureFullPath(const std::string& Name, const TCHAR* FullPath);

	CTexture* FindTexture(const std::string& Name);

#pragma endregion  Texture

#pragma region Material

	bool CreateMaterial(const std::string& Name);

	class CMaterial* FindMaterial(const std::string& Name);

#pragma endregion Material

private:
	void Free();
};
END