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
	mSounds = Com.mSounds;
}

CAudioComponent::CAudioComponent(CAudioComponent&& Com)
	: CSceneComponent(Com)
{
	mSounds = std::move(Com.mSounds);
}

CAudioComponent::~CAudioComponent()
{
	StopAll();
	mSounds.clear();
}



void CAudioComponent::Play(const std::string& KeyName, float Volume)
{
	auto iter = mSounds.find(KeyName);
	if (iter == mSounds.end())
	{
		return;
	}

	// 전달받은 Volume을 CSound::Play로 넘겨줌
	iter->second->Play(Volume);
}

void CAudioComponent::Stop(const std::string& KeyName)
{
	auto iter = mSounds.find(KeyName);
	if (iter != mSounds.end())
	{
		iter->second->Stop();
	}
}

void CAudioComponent::StopAll()
{
	for (auto& pair : mSounds)
	{
		if (pair.second)
		{
			pair.second->Stop();
		}
	}
}

bool CAudioComponent::IsPlaying(const std::string& KeyName)
{
	auto iter = mSounds.find(KeyName);
	if (iter != mSounds.end())
	{
		return iter->second->IsPlaying();
	}
	return false;
}

BOOL CAudioComponent::Init()
{
	CSceneComponent::Init();
	return TRUE;
}

BOOL CAudioComponent::Init(const char* FileName)
{
	CSceneComponent::Init(FileName);
	return TRUE;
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

void CAudioComponent::AddSound(const std::string& KeyName, const std::string& AssetName)
{
	CSound* pSound = nullptr;

	if (mScene)
	{
		pSound = mScene->GetAssetManager()->FindSound(AssetName);
	}
	else
	{
		pSound = CAssetManager::Get_Instance()->GetSoundManager()->FindSound(AssetName);
	}

	if (pSound)
	{
		mSounds[KeyName] = pSound;
	}
}

void CAudioComponent::AddSound(const std::string& KeyName, const std::string& AssetName, bool Loop, float Speed)
{
	// 기본 로드/찾기 로직 재사용
	AddSound(KeyName, AssetName);

	// 찾은 사운드에 속성 설정
	auto iter = mSounds.find(KeyName);
	if (iter != mSounds.end() && iter->second)
	{
		iter->second->SetLoop(Loop);
		iter->second->SetSpeed(Speed);
	}
}

// 2. FullPath를 받아서 로드하고 등록
void CAudioComponent::AddSound(const std::string& KeyName, const std::string& AssetName, const std::string& GroupName, bool Loop, const std::string& FullPath)
{
	CSound* pSound = nullptr;

	// 1. 로드 시도 (LoadSoundFullPath 사용)
	if (mScene)
	{
		// 이미 로드되어 있다면 내부에서 false 반환하겠지만, FindSound로 찾을 수 있음
		mScene->GetAssetManager()->LoadSoundFullPath(AssetName, GroupName, Loop, FullPath.c_str());
		pSound = mScene->GetAssetManager()->FindSound(AssetName);
	}
	else
	{
		CAssetManager::Get_Instance()->GetSoundManager()->LoadSoundFullPath(AssetName, GroupName, Loop, FullPath.c_str());
		pSound = CAssetManager::Get_Instance()->GetSoundManager()->FindSound(AssetName);
	}

	// 2. 등록
	if (pSound)
	{
		mSounds[KeyName] = pSound;
	}
}
