#include "pch.h"
#include "CSoundManager.h"

CSoundManager::CSoundManager()
{
}

CSoundManager::~CSoundManager()
{
	auto iter = mChannelGroupMap.begin();
	auto iterEnd = mChannelGroupMap.end();

	for (; iter != iterEnd; ++iter)
	{
		iter->second->release();
	}

	if (mSystem)
	{
		mSystem->release();
		mSystem->close();
	}
}

bool CSoundManager::Init()
{
	//FMOD::System 객체를 생성하면된다.
	FMOD_RESULT result = FMOD::System_Create(&mSystem);

	if (result != FMOD_OK)
	{
		return false;
	}

	//시스템 초기화
	result = mSystem->init(512, FMOD_INIT_NORMAL, nullptr);

	if (result != FMOD_OK)
	{
		return false;
	}

	//그룹 만들어 주기
	//마스터 그룹
	result = mSystem->getMasterChannelGroup(&mMasterGroup);
	if (result != FMOD_OK)
	{
		return false;
	}

	//맵에 등록해주기 
	mChannelGroupMap.insert(std::make_pair("Master", mMasterGroup));

	//하위 그룹도 등록해주기 
	CreateChannelGroup("BGM");
	CreateChannelGroup("Effect");
	CreateChannelGroup("UI");
	CreateChannelGroup("SFX");
	CreateChannelGroup("COMMON");
	CreateChannelGroup("FootStep");
	CreateChannelGroup("UISOUND");

	// 사운드 불러오기(컵헤드)
	{
		LoadSound("MDHR_LOGO_STING", "BGM", false, "Sound\\MDHR_LOGO_SOUND\\MDHR_LOGO_STING.wav");
		LoadSound("mus_dlc_title", "BGM", true, "Sound\\TITLE_SOUND\\mus_dlc_title.wav");
		LoadSound("Tutorial", "BGM", true, "Sound\\TUTORIAL_SOUND\\Tutorial.mp3");
		LoadSound("OverWorld", "BGM", true, "Sound\\OVER_WORLD_SOUND\\overworld_bgm.mp3");

		LoadSound("player_default_fire_loop_01", "SFX", true, "Sound\\GROUND_PLAYER_SOUND\\player_default_fire_loop_01.wav");
		LoadSound("player_default_fire_loop_02", "SFX", true, "Sound\\GROUND_PLAYER_SOUND\\player_default_fire_loop_02.wav");

		LoadSound("player_Spread_fire_loop_01", "SFX", true, "Sound\\Sound\\Player\\player_spreadshot_fire_loop.wav");

		LoadSound("player_jump_01", "SFX", false, "Sound\\GROUND_PLAYER_SOUND\\player_jump_01.wav");
		LoadSound("player_jump_02", "SFX", false, "Sound\\GROUND_PLAYER_SOUND\\player_jump_02.wav");
		LoadSound("player_jump_03", "SFX", false, "Sound\\GROUND_PLAYER_SOUND\\player_jump_03.wav");

		LoadSound("player_land_ground_01", "SFX", false, "Sound\\GROUND_PLAYER_SOUND\\player_land_ground_01.wav");

		LoadSound("player_dash_01", "SFX", false, "Sound\\GROUND_PLAYER_SOUND\\player_dash_01.wav");
		LoadSound("player_dash_02", "SFX", false, "Sound\\GROUND_PLAYER_SOUND\\player_dash_02.wav");
		LoadSound("player_dash_03", "SFX", false, "Sound\\GROUND_PLAYER_SOUND\\player_dash_03.wav");

		LoadSound("sfx_player_parry_slap_01", "Effect", false, "Sound\\GROUND_PLAYER_SOUND\\sfx_player_parry_slap_01.wav");

		LoadSound("player_parry_power_up_hit_01", "Effect", false, "Sound\\GROUND_PLAYER_SOUND\\player_parry_power_up_hit_01.wav");
		LoadSound("player_parry_power_up_full", "Effect", false, "Sound\\GROUND_PLAYER_SOUND\\player_parry_power_up_full.wav");

		LoadSound("explosion_boss_death_0001", "COMMON", false, "Sound\\BOSS_COMMON\\explosion_boss_death_0001.wav");

		LoadSound("player_weapon_charge_full_impact_01", "SFX", false, "Sound\\Sound\\Player\\player_weapon_charge_full_impact_01.wav");
		LoadSound("player_weapon_charge_full_impact_02", "SFX", false, "Sound\\Sound\\Player\\player_weapon_charge_full_impact_02.wav");
		LoadSound("player_weapon_charge_full_impact_03", "SFX", false, "Sound\\Sound\\Player\\player_weapon_charge_full_impact_03.wav");

		LoadSound("WorldMap_Footstep_005", "FootStep", false, "Sound\\Sound\\Player\\Player\\WorldMap_Footstep_005.wav");
		LoadSound("WorldMap_Footstep_006", "FootStep", false, "Sound\\Sound\\Player\\Player\\WorldMap_Footstep_006.wav");

		LoadSound("WorldMap_LevelSelect_BubbleAppear", "UISOUND", false, "Sound\\Sound\\UISFX\\WorldMap_LevelSelect_BubbleAppear.wav");
		LoadSound("WorldMap_LevelSelect_BubbleDisappear", "UISOUND", false, "Sound\\Sound\\UISFX\\WorldMap_LevelSelect_BubbleDisappear.wav");

		LoadSound("worldmap_menu_up", "UISOUND", false, "Sound\\Sound\\Overworld\\worldmap_menu_up.wav");
		LoadSound("WorldMap_LevelSelect_StartLevel", "UISOUND", false, "Sound\\Sound\\UISFX\\WorldMap_LevelSelect_StartLevel.wav");
		LoadSound("announcer_End_B", "UISOUND", false, "Sound\\Sound\\Announcer\\announcer_End_B.wav");
		LoadSound("announcer_End_A", "UISOUND", false, "Sound\\Sound\\Announcer\\announcer_End_A.wav");

		LoadSound("Clip_Joint_Calamity", "BGM", true, "Sound\\Sound\\1_Ribby_and_Croaks\\Clip_Joint_Calamity.mp3");
		LoadSound("Fiery_Frolic", "BGM", true, "Sound\\Sound\\2_Grim_Matchstick\\Fiery_Frolic.mp3");

		LoadSound("dragon_peashot_in", "SFX", false, "Sound\\Sound\\2_Grim_Matchstick\\dragon_peashot_in.wav");

		LoadSound("dragon_peashot_fire_01", "SFX", false, "Sound\\Sound\\2_Grim_Matchstick\\dragon_peashot_fire_01.wav");
		LoadSound("dragon_peashot_fire_02", "SFX", false, "Sound\\Sound\\2_Grim_Matchstick\\dragon_peashot_fire_03.wav");


		LoadSound("dragon_meteor_start_01", "SFX", false, "Sound\\Sound\\2_Grim_Matchstick\\dragon_meteor_start_01.wav");
		LoadSound("dragon_meteor_start_02", "SFX", false, "Sound\\Sound\\2_Grim_Matchstick\\dragon_meteor_start_02.wav");
		LoadSound("dragon_meteor_start_03", "SFX", false, "Sound\\Sound\\2_Grim_Matchstick\\dragon_meteor_start_03.wav");
		LoadSound("dragon_meteor_start_04", "SFX", false, "Sound\\Sound\\2_Grim_Matchstick\\dragon_meteor_start_04.wav");

		LoadSound("dragon_meteor_a_loop", "SFX", true, "Sound\\Sound\\2_Grim_Matchstick\\dragon_meteor_a_loop.wav");
		LoadSound("dragon_dash", "SFX", false, "Sound\\Sound\\2_Grim_Matchstick\\dragon_dash.wav");
		LoadSound("dragon_left_dragon_intro", "SFX", false, "Sound\\Sound\\2_Grim_Matchstick\\dragon_left_dragon_intro.wav");
		LoadSound("dragon_left_dragon_tongue_intro", "SFX", false, "Sound\\Sound\\2_Grim_Matchstick\\dragon_left_dragon_tongue_intro.wav");

		LoadSound("dragon_left_dragon_fire_start", "SFX", false, "Sound\\Sound\\2_Grim_Matchstick\\dragon_left_dragon_fire_start.wav");
		LoadSound("dragon_left_dragon_fire_loop", "SFX", true, "Sound\\Sound\\2_Grim_Matchstick\\dragon_left_dragon_fire_loop.wav");
		LoadSound("dragon_left_dragon_fire_end", "SFX", false, "Sound\\Sound\\2_Grim_Matchstick\\dragon_left_dragon_fire_end.wav");

		LoadSound("dragon_left_dragon_smoke_start", "SFX", false, "Sound\\Sound\\2_Grim_Matchstick\\dragon_left_dragon_smoke_start.wav");
		LoadSound("dragon_left_dragon_smoke_loop", "SFX", true, "Sound\\Sound\\2_Grim_Matchstick\\dragon_left_dragon_smoke_loop.wav");
		LoadSound("dragon_left_dragon_smoke_end", "SFX", false, "Sound\\Sound\\2_Grim_Matchstick\\dragon_left_dragon_smoke_end.wav");

		LoadSound("dragon_fire_marcher_B_crouch_start_01", "SFX", false, "Sound\\Sound\\2_Grim_Matchstick\\dragon_fire_marcher_B_crouch_start_01.wav");
		LoadSound("dragon_fire_marcher_B_crouch_start_02", "SFX", false, "Sound\\Sound\\2_Grim_Matchstick\\dragon_fire_marcher_B_crouch_start_02.wav");
		LoadSound("dragon_fire_marcher_B_crouch_start_03", "SFX", false, "Sound\\Sound\\2_Grim_Matchstick\\dragon_fire_marcher_B_crouch_start_03.wav");
		LoadSound("dragon_fire_marcher_B_crouch_start_04", "SFX", false, "Sound\\Sound\\2_Grim_Matchstick\\dragon_fire_marcher_B_crouch_start_04.wav");
		LoadSound("dragon_fire_marcher_B_crouch_start_05", "SFX", false, "Sound\\Sound\\2_Grim_Matchstick\\dragon_fire_marcher_B_crouch_start_05.wav");
		LoadSound("dragon_fire_marcher_B_crouch_start_06", "SFX", false, "Sound\\Sound\\2_Grim_Matchstick\\dragon_fire_marcher_B_crouch_start_06.wav");
		LoadSound("dragon_fire_marcher_B_crouch_start_07", "SFX", false, "Sound\\Sound\\2_Grim_Matchstick\\dragon_fire_marcher_B_crouch_start_07.wav");
		LoadSound("dragon_fire_marcher_B_crouch_start_08", "SFX", false, "Sound\\Sound\\2_Grim_Matchstick\\dragon_fire_marcher_B_crouch_start_08.wav");
		LoadSound("dragon_fire_marcher_B_crouch_start_09", "SFX", false, "Sound\\Sound\\2_Grim_Matchstick\\dragon_fire_marcher_B_crouch_start_09.wav");
		LoadSound("dragon_fire_marcher_B_crouch_start_10", "SFX", false, "Sound\\Sound\\2_Grim_Matchstick\\dragon_fire_marcher_B_crouch_start_10.wav");



		LoadSound("dragon_fire_marcher_B_jump_start_01", "SFX", false, "Sound\\Sound\\2_Grim_Matchstick\\dragon_fire_marcher_B_jump_start_01.wav");
		LoadSound("dragon_fire_marcher_B_jump_start_02", "SFX", false, "Sound\\Sound\\2_Grim_Matchstick\\dragon_fire_marcher_B_jump_start_02.wav");
		LoadSound("dragon_fire_marcher_B_jump_start_03", "SFX", false, "Sound\\Sound\\2_Grim_Matchstick\\dragon_fire_marcher_B_jump_start_03.wav");

		LoadSound("announcer_knockout_0004", "SFX", false, "Sound\\Sound\\Announcer\\announcer_knockout_0004.wav");
		LoadSound("knockout_bell", "SFX", false, "Sound\\Sound\\Announcer\\knockout_bell.wav");

		LoadSound("cutscene_pageturn_01", "SFX", false, "Sound\\Sound\\Book_Cutscene\\cutscene_pageturn_01.wav");
		LoadSound("cutscene_pageturn_02", "SFX", false, "Sound\\Sound\\Book_Cutscene\\cutscene_pageturn_02.wav");
		LoadSound("cutscene_pageturn_03", "SFX", false, "Sound\\Sound\\Book_Cutscene\\cutscene_pageturn_03.wav");
		LoadSound("Winner_Takes_All", "BGM", true, "Sound\\Sound\\Book_Cutscene\\Winner_Takes_All.mp3");

		LoadSound("explosion_boss_death_0001", "SFX", false, "Sound\\Sound\\Boss_Common\\explosion_boss_death_0001.wav");

	}

	{
		LoadSound("boss_farm_bgm", "BGM", true, "Sound\\farm\\boss_farm_bgm.mp3");

		LoadSound("potato_rise", "SFX", false, "Sound\\farm\\potato_rise.mp3");
		LoadSound("potato_ball", "SFX", false, "Sound\\farm\\potato_ball.mp3");
		LoadSound("potato_snake", "SFX", false, "Sound\\farm\\potato_snake.mp3");

		LoadSound("onion_rise", "SFX", false, "Sound\\farm\\onion_rise.mp3");
		LoadSound("onion_crying", "SFX", false, "Sound\\farm\\onion_crying.mp3");

		LoadSound("carrot_rise", "SFX", false, "Sound\\farm\\carrot_rise.mp3");

		LoadSound("carrot_proj_explode_1", "SFX", false, "Sound\\farm\\carrot_proj_explode_1.mp3");
		LoadSound("carrot_proj_explode_2", "SFX", false, "Sound\\farm\\carrot_proj_explode_2.mp3");
		LoadSound("carrot_proj_explode_3", "SFX", false, "Sound\\farm\\carrot_proj_explode_3.mp3");
		LoadSound("carrot_proj_explode_4", "SFX", false, "Sound\\farm\\carrot_proj_explode_4.mp3");

		LoadSound("carrot_attack_start", "SFX", false, "Sound\\farm\\carrot_attack_start.mp3");
		LoadSound("carrot_attack_loop", "SFX", false, "Sound\\farm\\carrot_attack_loop.mp3");
		LoadSound("carrot_beam", "SFX", false, "Sound\\farm\\carrot_beam.mp3");


	}

	SetGroupVolume("BGM", 30);
	SetGroupVolume("Effect", 10);
	SetGroupVolume("SFX", 80);
	SetGroupVolume("COMMON", 20);
	SetGroupVolume("FootStep", 50);
	SetGroupVolume("UISOUND", 100);

	return true;
}

void CSoundManager::Update()
{
	// 오디오 시스템을 갱신해준다. 매 프레임마다 실행 해줘야한다. 
	mSystem->update();
}

bool CSoundManager::CreateChannelGroup(const std::string& Name)
{
	FMOD::ChannelGroup* Group = FindChannelGroup(Name);

	if (Group)
	{
		return true;
	}

	FMOD_RESULT result = mSystem->createChannelGroup(Name.c_str(), &Group);

	if (result != FMOD_OK)
	{
		return false;
	}

	mMasterGroup->addGroup(Group, false);

	mChannelGroupMap.insert(std::make_pair(Name, Group));

	return true;
}

bool CSoundManager::LoadSound(const std::string& Name, const std::string& GroupName, bool Loop, const char* FileName)
{
	CSound* Sound = FindSound(Name);

	if (Sound)
	{
		return true;
	}

	FMOD::ChannelGroup* Group = FindChannelGroup(GroupName);

	//만약 지정한 그룹이 없으면 Master그룹을 지정해준다. 
	if (!Group)
	{
		Group = mMasterGroup;
	}

	Sound = new CSound;

	if (!Sound->LoadSound(mSystem, Group, Loop, FileName))
	{
		SAFE_DELETE(Sound);
		return false;
	}

	mSoundMap.insert(std::make_pair(Name, Sound));

	return true;
}

bool CSoundManager::LoadSoundFullPath(const std::string& Name, const std::string& GroupName, bool Loop,
	const char* FullPath)
{
	CSound* Sound = FindSound(Name);

	if (Sound)
	{
		return true;
	}

	FMOD::ChannelGroup* Group = FindChannelGroup(GroupName);

	//만약 지정한 그룹이 없으면 Master그룹을 지정해준다. 
	if (!Group)
	{
		Group = mMasterGroup;
	}

	Sound = new CSound;

	if (!Sound->LoadSoundFullPath(mSystem, Group, Loop, FullPath))
	{
		SAFE_DELETE(Sound);
		return false;
	}

	mSoundMap.insert(std::make_pair(Name, Sound));

	return true;
}

// 관리형 지속 재생
void CSoundManager::Play(const std::string& Name)
{
	CSound* Sound = FindSound(Name);

	if (!Sound)
	{
		std::cout << "사운드를 찾지 못 했습니다: " + Name << std::endl;
		ERR_MSG_BOX("사운드 경로 또는 이름을 확인하세요!");

		return;
	}

	Sound->Play();
}

// 일회성 사운드 재생
void Engine::CSoundManager::PlayOneShot(const std::string& Name)
{
	CSound* pSound = FindSound(Name);

	if (!pSound)
	{
		std::cout << "사운드를 찾지 못 했습니다: " + Name << std::endl;
		ERR_MSG_BOX("사운드 경로 또는 이름을 확인하세요!");

		return;
	}

	FMOD::Channel* pChannel = nullptr;
	FMOD_RESULT result = mSystem->playSound(pSound->GetFMODSound(), pSound->GetGroup(), false, &pChannel);

	if (result != FMOD_OK)
	{
		
		return;
	}

	if (pChannel)
	{
		// 루프 비활성화
		pChannel->setLoopCount(0);
	}
}


void CSoundManager::Stop(const std::string& Name)
{
	CSound* Sound = FindSound(Name);

	if (!Sound)
	{
		return;
	}

	Sound->Stop();
}

void CSoundManager::Pause(const std::string& Name)
{
	CSound* Sound = FindSound(Name);

	if (!Sound)
	{
		return;
	}

	Sound->Pause();
}

void CSoundManager::Resume(const std::string& Name)
{
	CSound* Sound = FindSound(Name);

	if (!Sound)
	{
		return;
	}

	Sound->Resume();
}

void CSoundManager::SetMasterVolume(int Volume)
{
	// int값이 몇이들어오든
	// 0 ~ 100
	// Volume > 100 -> 100 | 그 사이값은 그대로 사용 | Volume < 0 -> 0
	// Clamp
	Volume = CGameEngineMath::Clamp(Volume, 0, 100);
	mMasterGroup->setVolume(static_cast<float>(Volume) / 100.f);
}

void CSoundManager::SetGroupVolume(const std::string& GroupName, int Volume)
{
	FMOD::ChannelGroup* Group = FindChannelGroup(GroupName);

	if (!Group)
	{
		return;
	}

	Volume = CGameEngineMath::Clamp(Volume, 0, 100);

	Group->setVolume(static_cast<float>(Volume) / 100.f);
}

FMOD::ChannelGroup* CSoundManager::FindChannelGroup(const std::string& Name)
{
	auto iter = mChannelGroupMap.find(Name);

	if (iter == mChannelGroupMap.end())
	{
		return nullptr;
	}

	return iter->second;
}

void CSoundManager::ReleaseSound(class CAsset* Sound)
{
	auto iter = mSoundMap.find(Sound->GetName());

	if (iter != mSoundMap.end())
	{
		if (iter->second->GetRefCount() == 1)
		{
			mSoundMap.erase(iter);
		}
	}
}

CSound* CSoundManager::FindSound(const std::string& Name)
{
	auto iter = mSoundMap.find(Name);

	if (iter == mSoundMap.end())
	{
		return nullptr;
	}

	return iter->second;
}