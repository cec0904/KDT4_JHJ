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
	// Common
	// 우리가 사용할 프로파일 등록 
	// 프로파일등록
	 
	//플레이어 프로파일 셋팅 
	/*
		Interaction[Default] = Collision;
		Interaction[Player] = Ignore;
		Interaction[Monster] = Collision;
		Interaction[PlayerAttack] = Ignore;
		Interaction[MonsterAttack] = Collision;
	*/

	{
		CreateProfile("FireWorkCommon", ECollisionChannel::FireWorkCommon, true, ECollisionInteraction::Ignore);
		CreateProfile("FireWorkAttker", ECollisionChannel::FireWorkAttack, true, ECollisionInteraction::Ignore);
	}

	{
		CreateProfile("CollisionDebug", ECollisionChannel::ColliderCollision, true, ECollisionInteraction::Ignore);
		CreateProfile("Peashooter_EX", ECollisionChannel::CPeashooter_EX, true, ECollisionInteraction::Ignore);
		CreateProfile("Spread_EX", ECollisionChannel::CSpread_EX, true, ECollisionInteraction::Ignore);
		CreateProfile("CarrotBossTakingDamageCollider", ECollisionChannel::CarrotTakingCollider, true, ECollisionInteraction::Ignore);
		CreateProfile("Default", ECollisionChannel::Default, true, ECollisionInteraction::Collision);

		// 플레이어 
		CreateProfile("Player", ECollisionChannel::Player, true, ECollisionInteraction::Collision);
		CreateProfile("Sensor", ECollisionChannel::Sensor, true, ECollisionInteraction::Ignore);
		// 몬스터 
		CreateProfile("Monster", ECollisionChannel::Monster, true, ECollisionInteraction::Collision);

		// 플레이어 공격
		CreateProfile("PlayerAttack", ECollisionChannel::PlayerAttack, true, ECollisionInteraction::Ignore);
		// 몬스터 공격 
		CreateProfile("MonsterAttack", ECollisionChannel::MonsterAttack, true, ECollisionInteraction::Ignore);

		CreateProfile("ParryBead", ECollisionChannel::ParryBead, true, ECollisionInteraction::Collision);

		CreateProfile("SceneChangeCollider", ECollisionChannel::CSceneChangeCollision, true, ECollisionInteraction::Collision);
	}

	
	{
		CreateProfile("PixelCollision", ECollisionChannel::PixelCollision, true, ECollisionInteraction::Ignore);
		CreateProfile("Through_PixelCollision", ECollisionChannel::Through_PixelCollision, true, ECollisionInteraction::Ignore);

		// PEASHOT_BULLET
		CreateProfile("PEASHOT_BULLET", ECollisionChannel::PlayerAttack, true, ECollisionInteraction::Collision);

		// UI
		//CreateProfile("UI", ECollisionChannel::Ui, true, ECollisionInteraction::Ignore);

		// STATIC_OBJECT
		CreateProfile("STATIC_OBJECT", ECollisionChannel::StaticObject, true, ECollisionInteraction::Ignore);

		// Farm
		CreateProfile("FARM", ECollisionChannel::Farm, true, ECollisionInteraction::Collision);

		// Dragon_Tower
		CreateProfile("DRAGON_TOWER", ECollisionChannel::DragonTower, true, ECollisionInteraction::Ignore);

		// Potato
		CreateProfile("PotatoBossCollider", ECollisionChannel::PotatoBossCollider, true, ECollisionInteraction::Ignore);
		CreateProfile("PotatoBossTakingDamageCollider", ECollisionChannel::PotatoBossTakingCollider, true, ECollisionInteraction::Ignore);

		CreateProfile("PotatoBossAttackBall", ECollisionChannel::PotatoAttackBall, true, ECollisionInteraction::Ignore);
		CreateProfile("PotatoBossParryBall", ECollisionChannel::PotatoParryBall, true, ECollisionInteraction::Ignore);

		CreateProfile("CarrotilleryProjectile", ECollisionChannel::CarrotilleryProjectile, true, ECollisionInteraction::Collision);
		CreateProfile("CarrotBeamProjectile", ECollisionChannel::CarrotBeamProjectile, true, ECollisionInteraction::Ignore);

		CreateProfile("COnionTearProjectile", ECollisionChannel::OnionAttackTearsProjectile, true, ECollisionInteraction::Ignore);
		CreateProfile("OnionAttackTearsParryProjectile", ECollisionChannel::OnionAttackTearsParryProjectile, true, ECollisionInteraction::Ignore);

		//Onion
		CreateProfile("OnionBossCollider", ECollisionChannel::OnionBossCollider, true, ECollisionInteraction::Ignore);
		CreateProfile("OnionBossTakingDamageCollider", ECollisionChannel::OnionBossTakingCollider, true, ECollisionInteraction::Ignore);
		CreateProfile("TearsProjectile", ECollisionChannel::OnionAttackTearsProjectile, true, ECollisionInteraction::Ignore);

	
	}

	{
		//DragonPhase1
		CreateProfile("MeteoProjectile", ECollisionChannel::MeteoProjectile, true, ECollisionInteraction::Ignore);
		CreateProfile("DragonDamageBody", ECollisionChannel::DragonDamageBody, true, ECollisionInteraction::Ignore);
		CreateProfile("FireSmokeCollider", ECollisionChannel::FireSmokeCollider, true, ECollisionInteraction::Ignore);

		CreateProfile("DragonLevelPixelCollisionMap", ECollisionChannel::DragonPixelCollisionMap, true, ECollisionInteraction::Ignore);

		CreateProfile("DragonBeam", ECollisionChannel::DragonBeam, true, ECollisionInteraction::Ignore);
		CreateProfile("DragonParryBeam", ECollisionChannel::DragonParryBeam, true, ECollisionInteraction::Ignore);

		CreateProfile("CloudPlatform", ECollisionChannel::CloudPlatform, true, ECollisionInteraction::Ignore);

		SetInteraction("CloudPlatform", Engine::ECollisionChannel::Sensor, ECollisionInteraction::Collision);
		SetInteraction("Sensor", Engine::ECollisionChannel::CloudPlatform, ECollisionInteraction::Collision);
	}

	{
		SetInteraction("DragonDamageBody", ECollisionChannel::PlayerAttack, ECollisionInteraction::Collision);
		SetInteraction("PEASHOT_BULLET", ECollisionChannel::DragonDamageBody, ECollisionInteraction::Collision);

		SetInteraction("DragonDamageBody", ECollisionChannel::CPeashooter_EX, ECollisionInteraction::Collision);
		SetInteraction("Peashooter_EX", ECollisionChannel::DragonDamageBody, ECollisionInteraction::Collision);

		SetInteraction("DragonDamageBody", ECollisionChannel::CSpread_EX, ECollisionInteraction::Collision);
		SetInteraction("Spread_EX", Engine::ECollisionChannel::DragonDamageBody, ECollisionInteraction::Collision);

		
	}

	// SpreadBullet
	{
		// Spread_Ex <-> StaticObject
		SetInteraction("Spread_EX", Engine::ECollisionChannel::StaticObject, ECollisionInteraction::Collision);
		SetInteraction("STATIC_OBJECT", ECollisionChannel::CSpread_EX, ECollisionInteraction::Collision);

		// Spread_EX <-> PixelCollision
		SetInteraction("Spread_EX", Engine::ECollisionChannel::PixelCollision, ECollisionInteraction::Collision);
		SetInteraction("PixelCollision", ECollisionChannel::CSpread_EX, ECollisionInteraction::Collision);

		// Spread_Ex <-> PotatoBossTakingDamageCollider
		SetInteraction("Spread_EX", Engine::ECollisionChannel::PotatoBossTakingCollider, ECollisionInteraction::Collision);
		SetInteraction("PotatoBossTakingDamageCollider", ECollisionChannel::CSpread_EX, ECollisionInteraction::Collision);

		// Spread_Ex <-> OnionBossTakingDamageCollider
		SetInteraction("Spread_EX", Engine::ECollisionChannel::OnionBossTakingCollider, ECollisionInteraction::Collision);
		SetInteraction("OnionBossTakingDamageCollider", ECollisionChannel::CSpread_EX, ECollisionInteraction::Collision);

		// Spread_Ex <-> OnionBossTakingDamageCollider
		SetInteraction("Spread_EX", Engine::ECollisionChannel::CarrotTakingCollider, ECollisionInteraction::Collision);
		SetInteraction("CarrotBossTakingDamageCollider", ECollisionChannel::CSpread_EX, ECollisionInteraction::Collision);

		SetInteraction("Spread_EX", Engine::ECollisionChannel::CarrotilleryProjectile, ECollisionInteraction::Collision);
		SetInteraction("CarrotilleryProjectile", ECollisionChannel::CSpread_EX, ECollisionInteraction::Collision);

	}

	{
		// Peashooter_EX <-> PixelCollision
		SetInteraction("Peashooter_EX", ECollisionChannel::PixelCollision, ECollisionInteraction::Collision);
		SetInteraction("PixelCollision", ECollisionChannel::CPeashooter_EX, ECollisionInteraction::Collision);

		// Peashooter_EX <-> Through_PixelCollision
		SetInteraction("Peashooter_EX", ECollisionChannel::Through_PixelCollision, ECollisionInteraction::Collision);
		SetInteraction("Through_PixelCollision", ECollisionChannel::CPeashooter_EX, ECollisionInteraction::Collision);

		
		// Peashooter_EX <-> STATIC_OBJECT
		SetInteraction("Peashooter_EX", ECollisionChannel::StaticObject, ECollisionInteraction::Collision);
		SetInteraction("STATIC_OBJECT", ECollisionChannel::CPeashooter_EX, ECollisionInteraction::Collision);

		// Peashooter_EX <-> STATIC_OBJECT
		SetInteraction("Peashooter_EX", ECollisionChannel::PotatoBossTakingCollider, ECollisionInteraction::Collision);
		SetInteraction("PotatoBossTakingDamageCollider", ECollisionChannel::CPeashooter_EX, ECollisionInteraction::Collision);

		// Peashooter_EX <-> OnionBossTakingDamageCollider
		SetInteraction("Peashooter_EX", ECollisionChannel::OnionBossTakingCollider, ECollisionInteraction::Collision);
		SetInteraction("OnionBossTakingDamageCollider", ECollisionChannel::CPeashooter_EX, ECollisionInteraction::Collision);

		// Peashooter_EX <-> CarrotBossTakingDamageCollider
		SetInteraction("Peashooter_EX", ECollisionChannel::CarrotTakingCollider, ECollisionInteraction::Collision);
		SetInteraction("CarrotBossTakingDamageCollider", ECollisionChannel::CPeashooter_EX, ECollisionInteraction::Collision);

		// Peashooter_EX <-> CarrotilleryProjectile
		SetInteraction("Peashooter_EX", ECollisionChannel::CarrotilleryProjectile, ECollisionInteraction::Collision);
		SetInteraction("CarrotilleryProjectile", ECollisionChannel::CPeashooter_EX, ECollisionInteraction::Collision);
	}

	{
		// PEASHOT_BULLET <-> this(자기자신)
		SetInteraction("PEASHOT_BULLET", ECollisionChannel::PlayerAttack, ECollisionInteraction::Ignore);

		// Scnsor <-> PixelCollision
		SetInteraction("Sensor", ECollisionChannel::PixelCollision, ECollisionInteraction::Collision);
		SetInteraction("PixelCollision", ECollisionChannel::Sensor, ECollisionInteraction::Collision);

		// Sensor <-> Through_PixelCollision
		SetInteraction("Through_PixelCollision", ECollisionChannel::Sensor, ECollisionInteraction::Collision);
		SetInteraction("Sensor", ECollisionChannel::Through_PixelCollision, ECollisionInteraction::Collision);

		// Sensor <-> Player
		SetInteraction("Sensor", ECollisionChannel::Player, ECollisionInteraction::Ignore);
		SetInteraction("Player", ECollisionChannel::Sensor, ECollisionInteraction::Ignore);

		// Sensor <-> PotatoBossCollider
		SetInteraction("PotatoBossCollider", ECollisionChannel::Sensor, ECollisionInteraction::Collision);
		SetInteraction("Sensor", ECollisionChannel::PotatoBossCollider, ECollisionInteraction::Collision);

		// PEASHOT_BULLET(PlayerAttack <-> CarrotTakingCollider)
		SetInteraction("CarrotBossTakingDamageCollider", ECollisionChannel::PlayerAttack, ECollisionInteraction::Collision);
		SetInteraction("PEASHOT_BULLET", ECollisionChannel::CarrotTakingCollider, ECollisionInteraction::Collision);

		// PEASHOT_BULLET(PlayerAttack <-> PotatoBossTakingDamageCollider)
		SetInteraction("PotatoBossTakingDamageCollider", ECollisionChannel::PlayerAttack, ECollisionInteraction::Collision);
		SetInteraction("PEASHOT_BULLET", ECollisionChannel::PotatoBossTakingCollider, ECollisionInteraction::Collision);

		// PEASHOT_BULLET(PlayerAttack) <-> TearsProjectile
		SetInteraction("OnionBossTakingDamageCollider", ECollisionChannel::PlayerAttack, ECollisionInteraction::Collision);
		SetInteraction("PEASHOT_BULLET", ECollisionChannel::PotatoBossTakingCollider, ECollisionInteraction::Collision);

		// Farm <-> Player, 
		SetInteraction("Player", ECollisionChannel::Farm, ECollisionInteraction::Collision);
		SetInteraction("FARM", ECollisionChannel::Player, ECollisionInteraction::Collision);

		// Player <-> DragonTower
		SetInteraction("Player", ECollisionChannel::DragonTower, ECollisionInteraction::Collision);
		SetInteraction("DRAGON_TOWER", ECollisionChannel::Player, ECollisionInteraction::Collision);

		// Player <-> OnionBossTakingDamageCollider
		SetInteraction("OnionBossTakingDamageCollider", ECollisionChannel::Player, ECollisionInteraction::Collision);
		SetInteraction("Player", ECollisionChannel::OnionBossTakingCollider, ECollisionInteraction::Collision);

		// Player <-> TearsProjectile
		SetInteraction("TearsProjectile", ECollisionChannel::Player, ECollisionInteraction::Collision);
		SetInteraction("Player", ECollisionChannel::OnionAttackTearsProjectile, ECollisionInteraction::Collision);

		// Player <-> PotatoParryBall
		SetInteraction("PotatoBossParryBall", ECollisionChannel::Player, ECollisionInteraction::Collision);
		SetInteraction("Player", ECollisionChannel::PotatoParryBall, ECollisionInteraction::Collision);

		// Player <-> PotatoBossAttackBall
		SetInteraction("PotatoBossAttackBall", ECollisionChannel::Player, ECollisionInteraction::Collision);
		SetInteraction("Player", ECollisionChannel::PotatoAttackBall, ECollisionInteraction::Collision);

		// PotatoBossCollider <-> PotatoBossTakingDamageCollider
		SetInteraction("PotatoBossCollider", ECollisionChannel::PotatoBossTakingCollider, ECollisionInteraction::Ignore);
		SetInteraction("PotatoBossTakingDamageCollider", ECollisionChannel::PotatoBossCollider, ECollisionInteraction::Ignore);
		
		// PEASHOT_BULLET  to ParryBead
		SetInteraction("PEASHOT_BULLET", ECollisionChannel::ParryBead, ECollisionInteraction::Ignore);
		SetInteraction("ParryBead", ECollisionChannel::PlayerAttack, ECollisionInteraction::Ignore);

	}

	{
		// Player <-> OnionAttackTearsParryProjectile
		SetInteraction("Player", ECollisionChannel::OnionAttackTearsParryProjectile, ECollisionInteraction::Collision);
		SetInteraction("OnionAttackTearsParryProjectile", ECollisionChannel::Player, ECollisionInteraction::Collision);

		// OnionAttackTearsParryProjectile <-> PixelCollision
		SetInteraction("OnionAttackTearsParryProjectile", ECollisionChannel::PixelCollision, ECollisionInteraction::Collision);
		SetInteraction("PixelCollision", ECollisionChannel::OnionAttackTearsParryProjectile, ECollisionInteraction::Collision);
	}

	{
		// Player <-> CarrotBeamProjectile
		SetInteraction("Player", ECollisionChannel::CarrotBeamProjectile, ECollisionInteraction::Collision);
		SetInteraction("CarrotBeamProjectile", ECollisionChannel::Player, ECollisionInteraction::Collision);

		// Player <-> COnionTearProjectile
		SetInteraction("Player", ECollisionChannel::OnionAttackTearsProjectile, ECollisionInteraction::Collision);
		SetInteraction("COnionTearProjectile", ECollisionChannel::Player, ECollisionInteraction::Collision);

		// COnionTearProjectile <-> PixelCollision
		SetInteraction("COnionTearProjectile", ECollisionChannel::PixelCollision, ECollisionInteraction::Collision);
		SetInteraction("PixelCollision", ECollisionChannel::OnionAttackTearsProjectile, ECollisionInteraction::Collision);

		/*SetInteraction("PlayerAttack", ECollisionChannel::CarrotilleryProjectile, ECollisionInteraction::Collision);
		SetInteraction("CarrotilleryProjectile", ECollisionChannel::PlayerAttack, ECollisionInteraction::Collision);*/

		// Player <-> PixelCollision
		SetInteraction("Player", ECollisionChannel::Player, ECollisionInteraction::Ignore);
		SetInteraction("Player", ECollisionChannel::PlayerAttack, ECollisionInteraction::Ignore);

		// Player <-> STATIC_OBJECT
		SetInteraction("Player", ECollisionChannel::StaticObject, ECollisionInteraction::Collision);
		SetInteraction("STATIC_OBJECT", ECollisionChannel::Player, ECollisionInteraction::Collision);

		SetInteraction("Sensor", ECollisionChannel::StaticObject, ECollisionInteraction::Collision);
		SetInteraction("STATIC_OBJECT", ECollisionChannel::Sensor, ECollisionInteraction::Collision);

		//PlayerAttack
		SetInteraction("PlayerAttack", ECollisionChannel::Default, ECollisionInteraction::Collision);
		SetInteraction("PlayerAttack", ECollisionChannel::Monster, ECollisionInteraction::Collision);

		//MonsterAttack
		SetInteraction("MonsterAttack", ECollisionChannel::Default, ECollisionInteraction::Collision);
		SetInteraction("MonsterAttack", ECollisionChannel::Player, ECollisionInteraction::Collision);

		//Monster
		SetInteraction("Monster", ECollisionChannel::MonsterAttack, ECollisionInteraction::Ignore);
		SetInteraction("Monster", ECollisionChannel::Monster, ECollisionInteraction::Ignore);

	}

	{
		// PEASHOT_BULLET to Pixel
		SetInteraction("PixelCollision", ECollisionChannel::PlayerAttack, ECollisionInteraction::Collision);
		SetInteraction("PEASHOT_BULLET", ECollisionChannel::PixelCollision, ECollisionInteraction::Collision);

		// PEASHOT_BULLET to Through_PixelCollision
		SetInteraction("Through_PixelCollision", ECollisionChannel::PlayerAttack, ECollisionInteraction::Collision);
		SetInteraction("PEASHOT_BULLET", ECollisionChannel::Through_PixelCollision, ECollisionInteraction::Collision);

		// Collision to 
		SetInteraction("CollisionDebug", ECollisionChannel::ColliderCollision, ECollisionInteraction::Ignore);
		SetInteraction("CollisionDebug", ECollisionChannel::PixelCollision, ECollisionInteraction::Ignore);

		SetInteraction("CollisionDebug", ECollisionChannel::Default, ECollisionInteraction::Ignore);
		SetInteraction("CollisionDebug", ECollisionChannel::Player, ECollisionInteraction::Ignore);

		SetInteraction("CollisionDebug", ECollisionChannel::Monster, ECollisionInteraction::Ignore);
		SetInteraction("CollisionDebug", ECollisionChannel::MonsterAttack, ECollisionInteraction::Ignore);

		SetInteraction("STATIC_OBJECT", ECollisionChannel::Player, ECollisionInteraction::Collision);
		SetInteraction("STATIC_OBJECT", ECollisionChannel::PlayerAttack, ECollisionInteraction::Collision);
		SetInteraction("PEASHOT_BULLET", ECollisionChannel::StaticObject, ECollisionInteraction::Collision);


		SetInteraction("ParryBead", ECollisionChannel::Player, ECollisionInteraction::Collision);
		SetInteraction("ParryBead", ECollisionChannel::Sensor, ECollisionInteraction::Ignore);

		SetInteraction("Player", ECollisionChannel::ParryBead, ECollisionInteraction::Collision);

		SetInteraction("Player", ECollisionChannel::CSceneChangeCollision, ECollisionInteraction::Collision);
		SetInteraction("SceneChangeCollider", ECollisionChannel::Player, ECollisionInteraction::Collision);
	}

	{
		// Player <-> Meteo
		SetInteraction("Player", ECollisionChannel::MeteoProjectile, ECollisionInteraction::Collision);
		SetInteraction("MeteoProjectile", ECollisionChannel::Player, ECollisionInteraction::Collision);

		// Player <-> DragonBeam
		SetInteraction("Player", ECollisionChannel::DragonBeam, ECollisionInteraction::Collision);
		SetInteraction("DragonBeam", ECollisionChannel::Player, ECollisionInteraction::Collision);

		SetInteraction("Player", ECollisionChannel::DragonParryBeam, ECollisionInteraction::Collision);
		SetInteraction("DragonParryBeam", ECollisionChannel::Player, ECollisionInteraction::Collision);

		SetInteraction("Player", ECollisionChannel::FireSmokeCollider, ECollisionInteraction::Collision);
		SetInteraction("FireSmokeCollider", ECollisionChannel::Player, ECollisionInteraction::Collision);

		//CreateProfile("DragonLevelPixelCollisionMap", ECollisionChannel::DragonPixelCollisionMap, true, ECollisionInteraction::Ignore);

		// DragonLevelPixelCollisionMap <-> PEASHOT_BULLET
		SetInteraction("DragonLevelPixelCollisionMap", ECollisionChannel::PlayerAttack, ECollisionInteraction::Collision);
		SetInteraction("PEASHOT_BULLET", ECollisionChannel::DragonPixelCollisionMap, ECollisionInteraction::Collision);

		// DragonLevelPixelCollisionMap <-> Peashooter_EX
		SetInteraction("DragonLevelPixelCollisionMap", ECollisionChannel::CPeashooter_EX, ECollisionInteraction::Collision);
		SetInteraction("Peashooter_EX", ECollisionChannel::DragonPixelCollisionMap, ECollisionInteraction::Collision);

		SetInteraction("DragonLevelPixelCollisionMap", ECollisionChannel::CSpread_EX, ECollisionInteraction::Collision);
		SetInteraction("Spread_EX", ECollisionChannel::DragonPixelCollisionMap, ECollisionInteraction::Collision);


		SetInteraction("FireWorkAttker", ECollisionChannel::Player, ECollisionInteraction::Collision);
		SetInteraction("Player", ECollisionChannel::FireWorkAttack, ECollisionInteraction::Collision);
	}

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
