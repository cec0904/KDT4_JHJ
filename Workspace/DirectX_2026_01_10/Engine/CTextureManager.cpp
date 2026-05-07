#include "pch.h"
#include "CTextureManager.h"


#include "CTexture.h"

USINGNAMESPACE(Engine)

CTextureManager::CTextureManager()
{

}

CTextureManager::~CTextureManager()
{
	
}

HRESULT CTextureManager::Init()
{

	return S_OK;
}

bool CTextureManager::LoadTexture(const std::string& Name, const TCHAR* FileName)
{
	CTexture* Texture = FindTexture(Name);

	if (Texture)
	{
		return true;
	}

	Texture = new CTexture;

	if (!Texture->LoadTexture(FileName))
	{
		SAFE_DELETE(Texture);
		return false;
	}

	mTextureMap.insert(std::make_pair(Name, Texture));

	return true;
}

bool CTextureManager::LoadTextureFullPath(const std::string& Name, const TCHAR* FullPath)
{
	CTexture* Texture = FindTexture(Name);

	if (Texture)
	{
		return true;
	}

	Texture = new CTexture;

	if (!Texture->LoadTextureFullPath(FullPath))
	{
		SAFE_DELETE(Texture);
		return false;
	}

	mTextureMap.insert(std::make_pair(Name, Texture));

	return true;
}

//텍스쳐 여러장 불러오기
bool CTextureManager::LoadTexture(const std::string& Name, const std::vector<const TCHAR*>& FileName)
{
	CTexture* Texture = FindTexture(Name);

	if (Texture)
	{
		return true;
	}

	Texture = new CTexture;

	if (!Texture->LoadTexture(FileName))
	{
		SAFE_DELETE(Texture);
		return false;
	}

	mTextureMap.insert(std::make_pair(Name, Texture));

	return true;
}

bool CTextureManager::LoadTextureFullPath(const std::string& Name, const std::vector<const TCHAR*>& FullPath)
{
	CTexture* Texture = FindTexture(Name);

	if (Texture)
	{
		return true;
	}

	Texture = new CTexture;

	if (!Texture->LoadTextureFullPath(FullPath))
	{
		SAFE_DELETE(Texture);
		return false;
	}

	mTextureMap.insert(std::make_pair(Name, Texture));

	return true;
}

//규칙적인 파일이름으로 여러장 불러온다.
bool CTextureManager::LoadTexture(const std::string& Name, const TCHAR* FileName, const TCHAR* Ext, int Count)
{
	CTexture* Texture = FindTexture(Name);

	if (Texture)
	{
		return true;
	}

	Texture = new CTexture;

	if (!Texture->LoadTexture(FileName, Ext, Count))
	{
		SAFE_DELETE(Texture);
		return false;
	}

	mTextureMap.insert(std::make_pair(Name, Texture));

	return true;
}

CTexture* CTextureManager::FindTexture(const std::string& Name)
{
	auto iter = mTextureMap.find(Name);

	if (iter == mTextureMap.end())
	{
		return nullptr;
	}
	return iter->second;
}

void CTextureManager::ReleaseTexture(CAsset* Texture)
{
	auto iter = mTextureMap.find(Texture->GetName());

	if (iter != mTextureMap.end())
	{
		// 다른데서 사용하고 있을때 해당 에셋을 지우면 안되니까!
		if (iter->second->GetRefCount() == 1)
		{
			mTextureMap.erase(iter);
		}
	}
}
