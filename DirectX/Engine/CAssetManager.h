#pragma once
#include "Engine_Defines.h"

BEGIN(Engine)
class CMeshManager;
class CTextureManager;
class CMaterialManager;
class CAsset;
END

BEGIN(Engine)
class CAssetManager final
{
private:
	DECLARE_SINGLETON(CAssetManager)

private:
	CMeshManager*		mMeshManager = nullptr;
	CTextureManager*	mTextureManager = nullptr;
	CMaterialManager*	mMaterialManager = nullptr;

public:
	CMeshManager* Get_MeshManger()
	{
		return mMeshManager;
	}

	CTextureManager* Get_TextureManger()
	{
		return mTextureManager;
	}

	CMaterialManager* Get_MaterialManger()
	{
		return mMaterialManager;
	}

private:
	CAssetManager();
	virtual ~CAssetManager();

public:
	HRESULT Initialize();
	void ReleaseAsset(CAsset* Asset);
	void Free();

};
END