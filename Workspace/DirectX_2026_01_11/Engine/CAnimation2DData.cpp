#include "pch.h"

#include "CAssetManager.h"
#include "CScene.h"
#include "CSceneAssetManager.h"
#include "CTexture.h"
#include "CTextureManager.h"

#include "CAnimation2DData.h"
#include "CImage.h"

USINGNAMESPACE(Engine)

CAnimation2DData::CAnimation2DData()
{
	 //mAssetType = EAssetType::Animation2D; // 혹은 이렇게 멤버 이니셜라이저를 사용하세요.
}

CAnimation2DData::~CAnimation2DData()
{
}

void CAnimation2DData::SetTexture(class CTexture* Texture)
{
	mTexture = Texture;
}

void CAnimation2DData::SetTexture(const std::string& TextureName)
{
	if (mScene)
	{
		mTexture = mScene->GetAssetManager()->FindTexture(TextureName);
	}
	else
	{
		mTexture = CAssetManager::Get_Instance()->Get_TextureManger()->FindTexture(TextureName);
	}
}

void CAnimation2DData::SetTexture(const std::string& Name, const TCHAR* FileName)
{
	if (mScene)
	{
		if (!mScene->GetAssetManager()->LoadTexture(Name, FileName))
		{
			return;
		}
		mTexture = mScene->GetAssetManager()->FindTexture(Name);
	}
	else
	{
		if (!CAssetManager::Get_Instance()->Get_TextureManger()->LoadTexture(Name, FileName))
		{
			return;
		}

		mTexture = CAssetManager::Get_Instance()->Get_TextureManger()->FindTexture(Name);
	}

}

void CAnimation2DData::SetTexture(const std::string& Name, std::vector<const TCHAR*> FileName)
{
	if (mScene)
	{
		if (!mScene->GetAssetManager()->LoadTexture(Name, FileName))
		{
			return;
		}
		mTexture = mScene->GetAssetManager()->FindTexture(Name);
	}
	else
	{
		if (!CAssetManager::Get_Instance()->Get_TextureManger()->LoadTexture(Name, FileName))
		{
			return;
		}

		mTexture = CAssetManager::Get_Instance()->Get_TextureManger()->FindTexture(Name);
	}
}

void CAnimation2DData::SetTexture(const std::string& Name, const TCHAR* FileName, const TCHAR* Ext, int Count)
{
	if (mScene)
	{
		if (!mScene->GetAssetManager()->LoadTexture(Name, FileName, Ext, Count))
		{
			return;
		}
		mTexture = mScene->GetAssetManager()->FindTexture(Name);
	}
	else
	{
		if (!CAssetManager::Get_Instance()->Get_TextureManger()->LoadTexture(Name, FileName, Ext, Count))
		{
			return;
		}

		mTexture = CAssetManager::Get_Instance()->Get_TextureManger()->FindTexture(Name);
	}
}

void CAnimation2DData::SetTextureFullPath(const std::string& Name, const TCHAR* FullPath)
{
	if (mScene)
	{
		if (!mScene->GetAssetManager()->LoadTextureFullPath(Name, FullPath))
		{
			return;
		}
		mTexture = mScene->GetAssetManager()->FindTexture(Name);
	}
	else
	{
		if (!CAssetManager::Get_Instance()->Get_TextureManger()->LoadTextureFullPath(Name, FullPath))
		{
			return;
		}

		mTexture = CAssetManager::Get_Instance()->Get_TextureManger()->FindTexture(Name);
	}
}

void CAnimation2DData::SetTextureFullPath(const std::string& Name, const std::vector<const TCHAR*>& FullPath)
{
	if (mScene)
	{
		if (!mScene->GetAssetManager()->LoadTextureFullPath(Name, FullPath))
		{
			return;
		}
		mTexture = mScene->GetAssetManager()->FindTexture(Name);
	}
	else
	{
		if (!CAssetManager::Get_Instance()->Get_TextureManger()->LoadTextureFullPath(Name, FullPath))
		{
			return;
		}

		mTexture = CAssetManager::Get_Instance()->Get_TextureManger()->FindTexture(Name);
	}
}

void CAnimation2DData::AddFrame(const FVector2D& Start, const FVector2D& Size)
{
	FAnimationFrame Frame;
	Frame.Start = Start;
	Frame.Size = Size;

	mFrameList.emplace_back(Frame);
}

void CAnimation2DData::AddFrame(float StartX, float StartY, float SizeX, float SizeY)
{
	FAnimationFrame Frame;
	Frame.Start = FVector2D(StartX, StartY);
	Frame.Size = FVector2D(SizeX, SizeY);

	mFrameList.emplace_back(Frame);
}

void CAnimation2DData::AddFrameIndex(int FrameIndex)
{
	FAnimationFrame Frame = {};

	// SetTexture로 로드된 텍스처 벡터에서 해당 인덱스의 텍스처를 가져옵니다.
	const FTextureInfo* pTextureInfo = mTexture->GetTexture(FrameIndex);

	if (nullptr != pTextureInfo)
	{
		Frame.Start = FVector2D(0.f, 0.f);
		Frame.Size = FVector2D(static_cast<float>(pTextureInfo->Width), static_cast<float>(pTextureInfo->Height));
	}

	mFrameList.push_back(Frame);
}

void CAnimation2DData::AddFrameCount(int Count, const FVector2D& Start, const FVector2D& Size)
{
	mFrameList.clear();

	//사용할 만큼 미리 메모리 공간을 할당해둔다. 
	mFrameList.reserve(Count);

	for (int i = 0; i < Count; ++i)
	{
		FAnimationFrame Frame;
		Frame.Start = Start;
		Frame.Size = Size;

		mFrameList.emplace_back(Frame);
	}

}

void CAnimation2DData::AddFrameCount(int Count, float StartX, float StartY, float SizeX, float SizeY)
{
	mFrameList.clear();

	//사용할 만큼 미리 메모리 공간을 할당해둔다. 
	mFrameList.reserve(Count);

	for (int i = 0; i < Count; ++i)
	{
		FAnimationFrame Frame;
		Frame.Start = FVector2D(StartX, StartY);
		Frame.Size = FVector2D(SizeX, SizeY);

		mFrameList.emplace_back(Frame);
	}
}
