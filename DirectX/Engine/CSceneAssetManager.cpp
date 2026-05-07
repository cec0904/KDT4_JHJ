#include "pch.h"
#include "CSceneAssetManager.h"

#include "CAsset.h"
#include "CAssetManager.h"
#include "CMesh.h"
#include "CMeshManager.h"
#include "CTextureManager.h"

#include "CTexture.h"

#include "CMaterial.h"
#include "CMaterialManager.h"

USINGNAMESPACE(Engine)

CSceneAssetManager::CSceneAssetManager()
{

}

CSceneAssetManager::~CSceneAssetManager()
{
	CSceneAssetManager::Free();
}

bool CSceneAssetManager::Init()
{

	return true;
}

bool CSceneAssetManager::CreateMesh(const std::string& Name, void* VertexData, int Size, int Count,
	D3D11_USAGE VertexUsage, D3D11_PRIMITIVE_TOPOLOGY Primitiv, void* IndexData, int IndexSize, int IndexCount,
	DXGI_FORMAT Fmt, D3D11_USAGE IndexUsage)
{
	if (!CAssetManager::Get_Instance()->Get_MeshManger()->CreateMesh(Name, VertexData, Size, Count, VertexUsage, Primitiv, IndexData, IndexSize, IndexCount, Fmt, IndexUsage))
	{
		return false;
	}

	auto iter = mAssetMap.find(Name);

	if (iter != mAssetMap.end())
	{
		mAssetMap.insert(std::make_pair(Name, CAssetManager::Get_Instance()->Get_MeshManger()->FindMesh(Name)));
	}

	return true;
}

CMesh* CSceneAssetManager::FindMesh(const std::string& Name)
{
	auto iter = mAssetMap.find(Name);

	if (iter == mAssetMap.end())
	{
		CMesh* Mesh = CAssetManager::Get_Instance()->Get_MeshManger()->FindMesh(Name);

		if (!Mesh)
		{
			return nullptr;
		}

		mAssetMap.insert(std::make_pair(Name, Mesh));
		return Mesh;
	}

	return dynamic_cast<CMesh*>(iter->second.Get());
}

bool CSceneAssetManager::LoadTexture(const std::string& Name, const TCHAR* FileName)
{
	if (!CAssetManager::Get_Instance()->Get_TextureManger()->LoadTexture(Name, FileName))
	{
		return false;
	}

	auto iter = mAssetMap.find(Name);

	if (iter == mAssetMap.end())
	{
		mAssetMap.insert(std::make_pair(Name, CAssetManager::Get_Instance()->Get_TextureManger()->FindTexture(Name)));
	}

	return true;
}

bool CSceneAssetManager::LoadTextureFullPath(const std::string& Name, const TCHAR* FullPath)
{
	if (!CAssetManager::Get_Instance()->Get_TextureManger()->LoadTextureFullPath(Name, FullPath))
	{
		return false;
	}

	auto iter = mAssetMap.find(Name);

	if (iter == mAssetMap.end())
	{
		mAssetMap.insert(std::make_pair(Name, CAssetManager::Get_Instance()->Get_TextureManger()->FindTexture(Name)));
	}

	return true;
}

bool CSceneAssetManager::CreateMaterial(const std::string& Name)
{
	if (!CAssetManager::Get_Instance()->Get_MaterialManger()->CreateMaterial(Name))
	{
		return false;
	}

	auto iter = mAssetMap.find(Name);

	if (iter == mAssetMap.end())
	{
		mAssetMap.insert(std::make_pair(Name, CAssetManager::Get_Instance()->Get_MaterialManger()->FindMaterial(Name)));
	}

	return true;
}

class CMaterial* CSceneAssetManager::FindMaterial(const std::string& Name)
{
	auto iter = mAssetMap.find(Name);

	if (iter == mAssetMap.end())
	{
		CMaterial* Material = CAssetManager::Get_Instance()->Get_MaterialManger()->FindMaterial(Name);

		if (!Material)
		{
			return nullptr;
		}

		mAssetMap.insert(std::make_pair(Name, Material));

		return Material;
	}

	return dynamic_cast<CMaterial*>(iter->second.Get());
}

CTexture* CSceneAssetManager::FindTexture(const std::string& Name)
{
	auto iter = mAssetMap.find(Name);

	if (iter == mAssetMap.end())
	{
		CTexture* Texture = CAssetManager::Get_Instance()->Get_TextureManger()->FindTexture(Name);

		if (!Texture)
		{
			return nullptr;
		}

		mAssetMap.insert(std::make_pair(Name, Texture));
		return Texture;
	}

	return dynamic_cast<CTexture*>(iter->second.Get());
}

void CSceneAssetManager::Free()
{
	auto iter = mAssetMap.begin();

	for (; iter != mAssetMap.end();)
	{
		CAsset* Asset = iter->second;
		iter = mAssetMap.erase(iter);

		//릴리즈 따로 해줘야할거같다. 
		CAssetManager::Get_Instance()->ReleaseAsset(Asset);
	}
}