#include "pch.h"
#include "CAudioComponent.h"

#include "CSound.h"
#include "CSoundManager.h"
#include "CScene.h"
#include "CSceneAssetManager.h"
#include "CAssetManager.h"

USINGNAMESPACE(Engine);

CAudioComponent::CAudioComponent()
{

}

CAudioComponent::CAudioComponent(const CAudioComponent& Com)
	: CSceneComponent(Com)
{
}

CAudioComponent::CAudioComponent(CAudioComponent&& Com)
	: CSceneComponent(Com)
{
}

CAudioComponent::~CAudioComponent()
{
	if (mSound)
	{
		mSound->Stop();
	}
}

void CAudioComponent::SetSound(const std::string& Name)
{
	if (mScene)
	{
		mSound = mScene->GetAssetManager()->FindSound(Name);
	}
	else
	{
		mSound = CAssetManager::Get_Instance()->GetSoundManager()->FindSound(Name);
	}


	if (mSound)
	{
		mSound->Play();
	}
}

void CAudioComponent::SetSound(const std::string& Name, const std::string& GroupName, bool Loop, const char* FileName)
{
	if (mScene)
	{
		if (!mScene->GetAssetManager()->LoadSound(Name, GroupName, Loop, FileName))
		{
			return;
		}
		mSound = mScene->GetAssetManager()->FindSound(Name);

	}
	else
	{
		if (!CAssetManager::Get_Instance()->GetSoundManager()->LoadSound(Name, GroupName, Loop, FileName))
		{
			return;
		}
		mSound = CAssetManager::Get_Instance()->GetSoundManager()->FindSound(Name);
	}

	if (mSound)
	{
		mSound->Play();
	}
}

void CAudioComponent::LoadSoundFullPath(const std::string& Name, const std::string& GroupName, bool Loop,
	const char* FullPath)
{
	if (mScene)
	{
		if (!mScene->GetAssetManager()->LoadSoundFullPath(Name, GroupName, Loop, FullPath))
		{
			return;
		}
		mSound = mScene->GetAssetManager()->FindSound(Name);

	}
	else
	{
		if (!CAssetManager::Get_Instance()->GetSoundManager()->LoadSoundFullPath(Name, GroupName, Loop, FullPath))
		{
			return;
		}
		mSound = CAssetManager::Get_Instance()->GetSoundManager()->FindSound(Name);
	}

	if (mSound)
	{
		mSound->Play();
	}
}

BOOL CAudioComponent::Init()
{
	CSceneComponent::Init();

	return true;
}

BOOL CAudioComponent::Init(const char* FileName)
{
	CSceneComponent::Init(FileName);

	return true;
}

HRESULT CAudioComponent::Update(float DeltaTime)
{
	CSceneComponent::Update(DeltaTime);


	return S_OK;
}

CAudioComponent* CAudioComponent::Clone()
{
	return new CAudioComponent(*this);
}
