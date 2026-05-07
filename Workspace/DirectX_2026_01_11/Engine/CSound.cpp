#include "pch.h"
#include "CSound.h"

//FMOD 라이브러리 링크
#if defined(_DEBUG)
#pragma comment(lib, "../Bin/fmodL_vc.lib")
#else
#pragma comment(lib, "../Bin/fmod_vc.lib")
#endif

USINGNAMESPACE(Engine)

CSound::CSound()
{
}

CSound::~CSound()
{
}

bool CSound::LoadSound(FMOD::System* System, FMOD::ChannelGroup* Group, bool Loop, const char* FileName)
{
	mSystem = System;
	mGroup = Group;
	mLoop = Loop;

	char FullPath[MAX_PATH] = {};
	//문자열 복사
	//strcpy
	strcpy_s(FullPath, gRootPathMultibyte);
	//문자열 합치기
	//strcat
	strcat_s(FullPath, "Asset\\");
	strcat_s(FullPath, FileName);

	FMOD_MODE Mode = FMOD_DEFAULT;

	if (Loop)
	{
		Mode = FMOD_LOOP_NORMAL;
	}

	if (mSystem->createSound(FullPath, Mode, nullptr, &mSound) != FMOD_OK)
	{
		return false;
	}

	return true;
}

bool CSound::LoadSoundFullPath(FMOD::System* System, FMOD::ChannelGroup* Group, bool Loop, const char* FullPath)
{
	mSystem = System;
	mGroup = Group;
	mLoop = Loop;

	FMOD_MODE Mode = FMOD_DEFAULT;

	if (Loop)
	{
		Mode = FMOD_LOOP_NORMAL;
	}

	if (mSystem->createSound(FullPath, Mode, nullptr, &mSound) != FMOD_OK)
	{
		return false;
	}

	return true;
}

void CSound::Play(float Volume)
{
	// 1. 소리를 일시정지 상태로 생성 (속성 설정을 위해)
	if (mSystem->playSound(mSound, mGroup, true, &mChannel) == FMOD_OK)
	{
		// 2. 루프 모드 설정 (LoadSound에서 설정된 mLoop 사용)
		mChannel->setMode(mLoop ? FMOD_LOOP_NORMAL : FMOD_LOOP_OFF);

		// [추가] 속도(Frequency) 설정
		float frequency = 0.0f;
		mSound->getDefaults(&frequency, nullptr);
		mChannel->setFrequency(frequency * mSpeed);

		// 3. 볼륨 설정
		mChannel->setVolume(Volume);

		// 4. 콜백 설정 (필요하다면)
		mChannel->setCallback(CSound::SoundEnd);

		// 5. 재생 시작
		mChannel->setPaused(false);
	}
}

void CSound::Stop()
{
	if (mChannel)
	{
		mChannel->stop();
		mChannel = nullptr;
	}
}

void CSound::Pause()
{
	// IsPlaying()은 채널이 존재하고, 재생 중(일시정지 포함)인지 확인.
	if (IsPlaying())
	{
		mChannel->setPaused(true);
	}
}

void CSound::Resume()
{
	// 채널이 유효한 상태인지 먼저 확인
	if (IsPlaying())
	{
		bool bPaused = false;
		mChannel->getPaused(&bPaused);

		if (bPaused)
		{
			mChannel->setPaused(false);
		}
	}
}

bool CSound::IsPlaying()
{
	if (!mChannel)
	{
		return false;
	}

	bool bPlaying = false;
	mChannel->isPlaying(&bPlaying);

	return bPlaying;
}

void CSound::SetVolume(float Volume)
{

}

FMOD_RESULT CSound::SoundEnd(
	FMOD_CHANNELCONTROL* channelcontrol, 
	FMOD_CHANNELCONTROL_TYPE controltype,
	FMOD_CHANNELCONTROL_CALLBACK_TYPE callbacktype, 
	void* commanddata1, 
	void* commanddata2)
{
	//std::cout << "Sound End" << std::endl;

	return FMOD_OK;
}


