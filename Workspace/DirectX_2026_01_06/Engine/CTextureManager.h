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

public:
	//텍스쳐 여러장 불러오기
	bool LoadTexture(const std::string& Name, const std::vector<const TCHAR*>& FileName);
	bool LoadTextureFullPath(const std::string& Name, const std::vector<const TCHAR*>& FullPath);
	//규칙적인 파일이름으로 여러장 불러온다.
	bool LoadTexture(const std::string& Name, const TCHAR* FileName, const TCHAR* Ext, int Count);

	CTexture* FindTexture(const std::string& Name);
	void ReleaseTexture(class CAsset* Texture);
};
END