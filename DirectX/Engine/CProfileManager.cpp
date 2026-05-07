#include "pch.h"
#include "CProfileManager.h"

USINGNAMESPACE(Engine);

IMPLEMENT_SINGLETON(CProfileManager);

CProfileManager::CProfileManager()
{

}

CProfileManager::~CProfileManager()
{
	CProfileManager::Free();
}

HRESULT CProfileManager::Initialize()
{
	//우리가 사용할 프로파일 등록 
	//프로파일등록 
	CreateProfile("Default", ECollisionChannel::Default, true, ECollisionInteraction::Collision);
	//플레이어 
	CreateProfile("Player", ECollisionChannel::Player, true, ECollisionInteraction::Collision);
	//몬스터 
	CreateProfile("Monster", ECollisionChannel::Monster, true, ECollisionInteraction::Collision);
	//플레이어 공격
	CreateProfile("PlayerAttack", ECollisionChannel::PlayerAttack, true, ECollisionInteraction::Ignore);
	//몬스터 공격 
	CreateProfile("MonsterAttack", ECollisionChannel::MonsterAttack, true, ECollisionInteraction::Ignore);


	//플레이어 프로파일 셋팅 
	/*
		Interaction[Default] = Collision;
		Interaction[Player] = Ignore;
		Interaction[Monster] = Collision;
		Interaction[PlayerAttack] = Ignore;
		Interaction[MonsterAttack] = Collision;
	*/
	SetInteraction("Player", ECollisionChannel::Player, ECollisionInteraction::Ignore);
	SetInteraction("Player", ECollisionChannel::PlayerAttack, ECollisionInteraction::Ignore);

	//PlayerAttack
	SetInteraction("PlayerAttack", ECollisionChannel::Default, ECollisionInteraction::Collision);
	SetInteraction("PlayerAttack", ECollisionChannel::Monster, ECollisionInteraction::Collision);

	//MonsterAttack
	SetInteraction("MonsterAttack", ECollisionChannel::Default, ECollisionInteraction::Collision);
	SetInteraction("MonsterAttack", ECollisionChannel::Player, ECollisionInteraction::Collision);

	//Monster
	SetInteraction("Monster", ECollisionChannel::MonsterAttack, ECollisionInteraction::Ignore);
	SetInteraction("Monster", ECollisionChannel::Monster, ECollisionInteraction::Ignore);

	return S_OK;
}

bool CProfileManager::CreateProfile(const std::string& Name,
									ECollisionChannel Channel, 
									bool Enable, 
									ECollisionInteraction Interaction)
{
	FCollisionProfile* Profile = FindProfile(Name);

	if (Profile != nullptr)
	{
		return false;
	}

	Profile = new FCollisionProfile();

	Profile->mName = Name;
	Profile->mChannel = Channel;
	Profile->mEnable = Enable;

	for (size_t i = 0; i < ENUMCLASS(ECollisionChannel::End); ++i)
	{
		Profile->mInteraction[i] = Interaction;
	}

	mProfileMap.insert(std::make_pair(Name, Profile));

	return true;
}

bool CProfileManager::SetInteraction(const std::string& Name, 
									ECollisionChannel Channel, 
									ECollisionInteraction Interaction)
{
	FCollisionProfile* Profile = FindProfile(Name);

	if (Profile == nullptr)
	{
		return false;
	}

	Profile->mInteraction[ENUMCLASS(Channel)] = Interaction;


	return true;
}

bool CProfileManager::SetEnable(const std::string& Name, bool Enable)
{
	FCollisionProfile* Profile = FindProfile(Name);

	if (Profile == nullptr)
	{
		return false;
	}
	Profile->mEnable = Enable;

	return false;
}

FCollisionProfile* CProfileManager::FindProfile(const std::string& Name)
{
	auto iter = mProfileMap.find(Name);

	if (iter == mProfileMap.end())
	{
		return nullptr;
	}

	return iter->second;
}

void CProfileManager::Free()
{
	auto iter = mProfileMap.begin();
	auto iterEnd = mProfileMap.end();

	for (; iter != iterEnd; ++iter)
	{
		//Safe_Delete(iter->second);
		SAFE_DELETE(iter->second);
	}
}
