#pragma once
#include "Engine_Defines.h"

BEGIN(Engine)
class CMeshManager;
class CTextureManager;
class CMaterialManager;
class CAnimation2DManager;
class CSoundManager;
class CAsset;
class CFontManager;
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
	CAnimation2DManager* mAnimation2DManager = nullptr;
	CSoundManager* mSoundManager = nullptr;
	CFontManager* mFontManager = nullptr;

public:
	CFontManager* GetFontManager() const
	{
		return mFontManager;
	}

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

	CAnimation2DManager* GetAnimationManager() const
	{
		return mAnimation2DManager;
	}

	CSoundManager* GetSoundManager() const
	{
		return mSoundManager;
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