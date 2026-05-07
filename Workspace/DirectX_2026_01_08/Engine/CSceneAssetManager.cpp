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

#include "CAnimation2DManager.h"
#include "CAnimation2DData.h"

#include "CFontManager.h"

#include "CSound.h"
#include "CSoundManager.h"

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


//텍스쳐 여러장 불러오기
bool CSceneAssetManager::LoadTexture(const std::string& Name, const std::vector<const TCHAR*>& FileName)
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

bool CSceneAssetManager::LoadTextureFullPath(const std::string& Name, const std::vector<const TCHAR*>& FullPath)
{
	if (!CAssetManager::Get_Instance()->Get_TextureManger()->LoadTexture(Name, FullPath))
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

//규칙적인 파일이름으로 여러장 불러온다.
bool CSceneAssetManager::LoadTexture(const std::string& Name, const TCHAR* FileName, const TCHAR* Ext, int Count)
{
	if (!CAssetManager::Get_Instance()->Get_TextureManger()->LoadTexture(Name, FileName, Ext, Count))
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

CTexture* CSceneAssetManager::FindTexture(const std::string& Name)
{
	auto iter = mAssetMap.find(Name);

	if (iter == mAssetMap.end())
	{
		CTexture* Texture = CAssetManager::Get_Instance()->Get_TextureManger()->FindTexture(Name);

		if (!Texture)
		{
			//ERR_MSG_BOX("CSceneAssetManager::FindTexture 여기서 Texture가 nullptr이야!!! 확인해!!");
			return nullptr;
		}

		mAssetMap.insert(std::make_pair(Name, Texture));
		return Texture;
	}

	return dynamic_cast<CTexture*>(iter->second.Get());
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

bool CSceneAssetManager::CreateAnimation(const std::string& Name)
{
	if (!CAssetManager::Get_Instance()->GetAnimationManager()->CreateAnimation(Name))
	{
		return false;
	}

	auto iter = mAssetMap.find(Name);

	if (iter == mAssetMap.end())
	{
		mAssetMap.insert(std::make_pair(Name, CAssetManager::Get_Instance()->GetAnimationManager()->FindAnimation(Name)));
	}

	return true;
}

CAnimation2DData* CSceneAssetManager::FindAnimation(const std::string& Name)
{
	auto iter = mAssetMap.find(Name);

	if (iter == mAssetMap.end())
	{
		CAnimation2DData* Animation = CAssetManager::Get_Instance()->GetAnimationManager()->FindAnimation(Name);

		if (!Animation)
		{
			return nullptr;
		}

		mAssetMap.insert(std::make_pair(Name, Animation));
		return Animation;
	}

	return dynamic_cast<CAnimation2DData*>(iter->second.Get());
}

//애니메이션에 각각 설정 해주기
bool CSceneAssetManager::SetAnimationTextureType(const std::string& Name, EAnimationTextureType Type)
{
	CAnimation2DData* Animation = FindAnimation(Name);
	if (!Animation)
	{
		return false;
	}

	Animation->SetAnimationTextureType(Type);
	return true;
}

//텍스쳐 불러오기 
//텍스쳐로 바로 넣어주기
bool CSceneAssetManager::SetAnimationTexture(const std::string& Name, CTexture* Texture)
{
	CAnimation2DData* Animation = FindAnimation(Name);
	if (!Animation)
	{
		return false;
	}

	Animation->SetTexture(Texture);
	return true;
}

//텍스쳐 이름으로 찾아와서 넣어주기
bool CSceneAssetManager::SetAnimationTexture(const std::string& Name, const std::string& TextureName)
{
	CAnimation2DData* Animation = FindAnimation(Name);
	if (!Animation)
	{
		return false;
	}

	Animation->SetTexture(TextureName);
	return true;
}

//이름이랑 파일경로 넣어주기
bool CSceneAssetManager::SetAnimationTexture(
	const std::string& Name,
	const std::string& TextureName,
	const TCHAR* FileName)
{
	CAnimation2DData* Animation = FindAnimation(Name);
	if (!Animation)
	{
		return false;
	}

	Animation->SetTexture(TextureName, FileName);
	return true;
}

//이름, 배열
bool CSceneAssetManager::SetAnimationTexture(
	const std::string& Name,
	const std::string& TextureName,
	std::vector<const TCHAR*> FileName)
{
	CAnimation2DData* Animation = FindAnimation(Name);
	if (!Animation)
	{
		return false;
	}

	Animation->SetTexture(TextureName, FileName);
	return true;
}

//이름 파일경로 확장자 갯수
bool CSceneAssetManager::SetAnimationTexture(
	const std::string& Name,
	const std::string& TextureName,
	const TCHAR* FileName, const TCHAR* Ext, int Count)
{
	CAnimation2DData* Animation = FindAnimation(Name);
	if (!Animation)
	{
		return false;
	}

	Animation->SetTexture(TextureName, FileName, Ext, Count);
	return true;
}

// 풀경로
bool CSceneAssetManager::SetAnimationTextureFullPath(
	const std::string& Name,
	const std::string& TextureName, 
	const TCHAR* FullPath)
{
	CAnimation2DData* Animation = FindAnimation(Name);
	if (!Animation)
	{
		return false;
	}

	Animation->SetTextureFullPath(TextureName, FullPath);
	return true;
}

// 풀경로 배열 
bool CSceneAssetManager::SetAnimationTextureFullPath(
	const std::string& Name,
	const std::string& TextureName, 
	const std::vector<const TCHAR*>& FullPath)
{
	CAnimation2DData* Animation = FindAnimation(Name);
	if (!Animation)
	{
		return false;
	}

	Animation->SetTextureFullPath(TextureName, FullPath);
	return true;
}

//FAnimationFrame 를 만들어주는 함수를 만들어주자!
bool CSceneAssetManager::AddAnimationFrame(const std::string& Name, const FVector2D& Start, const FVector2D& Size)
{
	CAnimation2DData* Animation = FindAnimation(Name);
	if (!Animation)
	{
		return false;
	}

	Animation->AddFrame(Start, Size);
	return true;
}

bool CSceneAssetManager::AddAnimationFrame(const std::string& Name, float StartX, float StartY, float SizeX, float SizeY)
{
	CAnimation2DData* Animation = FindAnimation(Name);
	if (!Animation)
	{
		return false;
	}

	Animation->AddFrame(StartX, StartY, SizeX, SizeY);
	return true;
}

bool CSceneAssetManager::AddAnimationFrameCount(const std::string& Name, int Count, const FVector2D& Start, const FVector2D& Size)
{
	CAnimation2DData* Animation = FindAnimation(Name);
	if (!Animation)
	{
		return false;
	}

	Animation->AddFrameCount(Count, Start, Size);
	return true;
}

bool CSceneAssetManager::AddAnimationFrameCount(const std::string& Name, int Count, float StartX, float StartY, float SizeX, float SizeY)
{
	CAnimation2DData* Animation = FindAnimation(Name);
	if (!Animation)
	{
		return false;
	}

	Animation->AddFrameCount(Count, StartX, StartY, SizeX, SizeY);
	return true;
}

bool CSceneAssetManager::LoadSound(const std::string& Name, const std::string& GroupName, bool Loop,
	const char* FileName)
{
	if (!CAssetManager::Get_Instance()->GetSoundManager()->LoadSound(Name, GroupName, Loop, FileName))
	{
		return false;
	}

	auto iter = mAssetMap.find(Name);

	if (iter == mAssetMap.end())
	{
		mAssetMap.insert(std::make_pair(Name, CAssetManager::Get_Instance()->GetSoundManager()->FindSound(Name)));
	}

	return true;
}

bool CSceneAssetManager::LoadSoundFullPath(const std::string& Name, const std::string& GroupName, bool Loop,
	const char* FullPath)
{
	if (!CAssetManager::Get_Instance()->GetSoundManager()->LoadSoundFullPath(Name, GroupName, Loop, FullPath))
	{
		return false;
	}

	auto iter = mAssetMap.find(Name);

	if (iter == mAssetMap.end())
	{
		mAssetMap.insert(std::make_pair(Name, CAssetManager::Get_Instance()->GetSoundManager()->FindSound(Name)));
	}

	return true;
}

CSound* CSceneAssetManager::FindSound(const std::string& Name)
{
	auto iter = mAssetMap.find(Name);

	if (iter == mAssetMap.end())
	{
		CSound* Sound = CAssetManager::Get_Instance()->GetSoundManager()->FindSound(Name);

		if (!Sound)
		{
			return nullptr;
		}

		mAssetMap.insert(std::make_pair(Name, Sound));
		return Sound;
	}

	return dynamic_cast<CSound*>(iter->second.Get());
}

//font

bool CSceneAssetManager::LoadFont(const std::string& Name, const TCHAR* FontName, int Weight, float FontSize,
	const TCHAR* LocalName, int Stretch)
{
	if (!CAssetManager::Get_Instance()->GetFontManager()->LoadFont(Name, FontName, Weight, FontSize, LocalName, Stretch))
	{
		return false;
	}

	auto iter = mAssetMap.find(Name);

	if (iter == mAssetMap.end())
	{
		mAssetMap.insert(std::make_pair(Name, CAssetManager::Get_Instance()->GetFontManager()->FindFont(Name)));
	}
	return true;
}

class CFont* CSceneAssetManager::FindFont(const std::string& Name)
{
	auto iter = mAssetMap.find(Name);

	if (iter == mAssetMap.end())
	{
		CFont* Font = CAssetManager::Get_Instance()->GetFontManager()->FindFont(Name);

		if (!Font)
		{
			return nullptr;
		}

		mAssetMap.insert(std::make_pair(Name, Font));
		return Font;
	}

	return dynamic_cast<CFont*>(iter->second.Get());
}

bool CSceneAssetManager::LoadFontCollection(const std::string& Name, const TCHAR* FileName)
{
	if (!CAssetManager::Get_Instance()->GetFontManager()->LoadFontCollection(Name, FileName))
	{
		return false;
	}

	auto iter = mAssetMap.find(Name);

	if (iter == mAssetMap.end())
	{
		mAssetMap.insert(std::make_pair(Name, CAssetManager::Get_Instance()->GetFontManager()->FindFontCollection(Name)));
	}
	return true;
}

class CFontCollection* CSceneAssetManager::FindFontCollection(const std::string& Name)
{
	auto iter = mAssetMap.find(Name);

	if (iter == mAssetMap.end())
	{
		CFontCollection* FontCollection = CAssetManager::Get_Instance()->GetFontManager()->FindFontCollection(Name);

		if (!FontCollection)
		{
			return nullptr;
		}

		mAssetMap.insert(std::make_pair(Name, FontCollection));
		return FontCollection;
	}

	return dynamic_cast<CFontCollection*>(iter->second.Get());
}

const TCHAR* CSceneAssetManager::GetFontFaceName(const std::string& CollectionName)
{
	return CAssetManager::Get_Instance()->GetFontManager()->GetFontFaceName(CollectionName);
}

bool CSceneAssetManager::CreateFontColor(unsigned int r, unsigned int g, unsigned int b, unsigned int a)
{
	return CAssetManager::Get_Instance()->GetFontManager()->CreateFontColor(r, g, b, a);
}

bool CSceneAssetManager::CreateFontColor(const FVector4D& Color)
{
	return CAssetManager::Get_Instance()->GetFontManager()->CreateFontColor(Color);
}

ID2D1SolidColorBrush* CSceneAssetManager::FindFontColor(unsigned int r, unsigned int g, unsigned int b, unsigned int a)
{
	return CAssetManager::Get_Instance()->GetFontManager()->FindFontColor(r, g, b, a);
}

ID2D1SolidColorBrush* CSceneAssetManager::FindFontColor(const FVector4D& Color)
{
	return CAssetManager::Get_Instance()->GetFontManager()->FindFontColor(Color);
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