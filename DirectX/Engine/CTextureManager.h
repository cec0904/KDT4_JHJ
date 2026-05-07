#pragma once
#include "Engine_Defines.h"

BEGIN(Engine)
class CTexture;
END

BEGIN(Engine)
class CTextureManager
{
	friend class CAssetManager;

private:
	CTextureManager();
	virtual ~CTextureManager();

private:
	std::unordered_map<std::string, CSharedPtr<CTexture>> mTextureMap;

public:
	HRESULT Init();

public:
	bool LoadTexture(const std::string& Name ,const TCHAR* FileName);
	bool LoadTextureFullPath(const std::string& Name, const TCHAR* FullPath);

	CTexture* FindTexture(const std::string& Name);
	void ReleaseTexture(class CAsset* Texture);
};
END