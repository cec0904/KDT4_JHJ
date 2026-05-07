#include "pch.h"
#include <Engine/CScene.h>
#include <Engine/CSceneObject.h>
#include "CContentObjectSpawnPoint.h"
#include "COnionTearsProjectile.h"
#include "COnionTearsParryProjectile.h"
#include "CCarrotilleryProjectile.h"
#include "CCarrotBeamProjectile.h"

#include "CMeteo.h"
#include "CDragonPeashotProjectile.h"
#include "CDragonPeashotParryProjectile.h"
#include "CCloudPlatform.h"

#include "CFireWorkLeader.h"
#include "CFireWorkA.h"
#include "CFireWorkB.h"
#include "CFireWorkC.h"

USINGNAMESPACE(Engine)
USINGNAMESPACE(Client)

std::vector<FVector2D> CContentObjectSpawnPoint::s_OnionSpawnPositions = {};
std::vector<FVector2D> CContentObjectSpawnPoint::s_CarrotSpawnPositions = {};
std::vector<FVector2D> CContentObjectSpawnPoint::s_CarrotBeamSpawnPositions = {};


CContentObjectSpawnPoint::CContentObjectSpawnPoint()
{

}

CContentObjectSpawnPoint::~CContentObjectSpawnPoint()
{

}

Engine::CSharedPtr<Engine::CSceneObject> CContentObjectSpawnPoint::SpawnOnionTears(Engine::CScene* pScene)
{
	if (!pScene)
	{
		ERR_MSG_BOX("pScene이 nullptr 입니다.");
		return nullptr;
	}


	// 1. 생성할 Vector
	if (s_OnionSpawnPositions.empty())
	{
		s_OnionSpawnPositions.emplace_back(-534.51f, 500.f);
		s_OnionSpawnPositions.emplace_back(513.63f, 550.f);
		s_OnionSpawnPositions.emplace_back(-284.63f, 550.f);
		s_OnionSpawnPositions.emplace_back(389.44f, 550.f);
	}

	const float BaseSpeed = 300.0f;

	int RnadomIndex = CGameEngineRandom::MainRandom.RandomInt(0, 1);

	// 2. 랜덤
	int PositionIndex = CGameEngineRandom::MainRandom.RandomInt(0, (int)s_OnionSpawnPositions.size() - 1);

	float PlusSpeedRandom = CGameEngineRandom::MainRandom.RandomFloat(50.0f, 100.0f);

	float FinalSpeed = BaseSpeed + PlusSpeedRandom;

	
	
	switch (RnadomIndex)
	{
	case 0:
	{
		Engine::FVector2D selectedPos = s_OnionSpawnPositions[PositionIndex];

		const int RandomIndex = CGameEngineRandom::MainRandom.RandomInt(0, 9);

		// 10% 확률로 패리 투사체 생성
		if (RandomIndex == 0)
		{
			auto pParryTear = pScene->CreateObj<Client::COnionTearsParryProjectile>("OnionParryTear");

			pParryTear->SetZOrder(Engine::FarmZorder::BOSS_BULLET);
			pParryTear->SetRelativePos({ selectedPos.x, selectedPos.y, 0.0f });
			pParryTear->SetSpeed(FinalSpeed);

			return static_cast<CSceneObject*>(pParryTear);
		}
		else
		{
			auto pTear = pScene->CreateObj<Client::COnionTearsProjectile>("OnionTear");

			pTear->SetZOrder(Engine::FarmZorder::BOSS_BULLET);
			pTear->SetRelativePos({ selectedPos.x, selectedPos.y, 0.0f });
			pTear->SetSpeed(FinalSpeed);

			return static_cast<CSceneObject*>(pTear);
		}

		break;
	}
	case 1:
	{
		return nullptr;

		break;
	}
	default:
	{
		return nullptr;

		break;
	}
		break;
	}
}

Engine::CSharedPtr<Client::CCarrotilleryProjectile> CContentObjectSpawnPoint::SpawnCarrotillery(Engine::CScene* pScene)
{
	if (!pScene)
	{
		return nullptr;
	}

	if (s_CarrotSpawnPositions.empty())
	{
		s_CarrotSpawnPositions.emplace_back(-534.51f, 300.f);
		s_CarrotSpawnPositions.emplace_back(513.63f, 300.f);
		s_CarrotSpawnPositions.emplace_back(-284.63f, 300.f);
		s_CarrotSpawnPositions.emplace_back(389.44f, 300.f);
	}

	int PositionIndex = CGameEngineRandom::MainRandom.RandomInt(0, (int)s_CarrotSpawnPositions.size() - 1);
	Engine::FVector2D selectedPos = s_CarrotSpawnPositions[PositionIndex];

	auto pProjectile = pScene->CreateObj<Client::CCarrotilleryProjectile>("Carrotillery");

	// 4. 위치 및 속도 설정
	pProjectile->SetRelativePos({ selectedPos.x, selectedPos.y, 0.0f });
	pProjectile->SetSpeed(CCupHeadGameDataBase::DataAcess.mCarrotilleryProjectileSpeed);
	pProjectile->SetDestroyYPos(CCupHeadGameDataBase::DataAcess.mCarrotilleryProjectileDestoryYPos);

	return pProjectile;
}

Engine::CSharedPtr<Client::CCarrotBeamProjectile> CContentObjectSpawnPoint::SpawnCarrotBeam(Engine::CScene* pScene, const Engine::FVector3D& _SpawnPos)
{
	if (!pScene)
	{
		return nullptr;
	}

	if (s_CarrotBeamSpawnPositions.empty())
	{
		s_CarrotBeamSpawnPositions.emplace_back(0.0f, 0.0f);
	}

	int PositionIndex = CGameEngineRandom::MainRandom.RandomInt(0, (int)s_CarrotBeamSpawnPositions.size() - 1);
	Engine::FVector3D selectedPos = _SpawnPos;

	auto pProjectile = pScene->CreateObj<Client::CCarrotBeamProjectile>("CarrotBeam");

	// 4. 위치 및 속도 설정
	pProjectile->SetRelativePos({ selectedPos.x, selectedPos.y, selectedPos.z });
	pProjectile->SetSpeed(CCupHeadGameDataBase::DataAcess.mCarrotBeamProjectileSpeed);

	pProjectile->SetDirection();

	return pProjectile;
}

Engine::CSharedPtr<Engine::CSceneObject> CContentObjectSpawnPoint::SpawnMeteor(Engine::CScene* pScene, const Engine::FVector3D& _SpawnPos)
{
	if (!pScene) 
		return nullptr;

	// 1. 메테오 생성
	auto meteor = pScene->CreateObj<Client::CMeteo>("Meteor");

	if (meteor)
	{
		meteor->SetName("Meteor");
		meteor->SetZOrder(Engine::DragonZorder::Meteo);
		meteor->SetWorldPos(_SpawnPos);

		// 2. 속성 설정 (기존 CreateMeteo에 있던 값들)
		meteor->SetMeteoSpeed(600.0f);
		meteor->SetWaveFrequency(3.0f);
		meteor->SetWaveAmplitude(400.0f);

		// 3. 반환 (CSharedPtr로 변환)
		return static_cast<Engine::CSceneObject*>(meteor);
	}

	return nullptr;
}

Engine::CSharedPtr<Engine::CSceneObject> CContentObjectSpawnPoint::SpawnDragonPeashot(Engine::CScene* pScene, const Engine::FVector3D& startPos, const Engine::FVector3D& dir, bool bIsParry)
{
	if (!pScene)
	{
		return nullptr;
	}

	if (bIsParry)
	{
		auto bullet = pScene->CreateObj<Client::CDragonPeashotParryProjectile>("PeashotParryBullet");

		if (bullet)
		{
			ASSET_MGR->GetSoundManager()->PlayOneShot("dragon_peashot_fire_02");

			bullet->SetWorldPos(startPos);
			bullet->SetSpeed(800.0f);
			bullet->SetDirection(dir);

			// CSceneObject 포인터로 캐스팅하여 반환 (CSharedPtr가 이를 받아줌)
			return static_cast<Engine::CSceneObject*>(bullet);
		}
	}
	else
	{
		auto bullet = pScene->CreateObj<Client::CDragonPeashotProjectile>("PeashotBullet");

		if (bullet)
		{
			// 사운드
			ASSET_MGR->GetSoundManager()->PlayOneShot("dragon_peashot_fire_01");

			bullet->SetWorldPos(startPos);
			bullet->SetSpeed(800.0f);
			bullet->SetDirection(dir);

			return static_cast<Engine::CSceneObject*>(bullet);
		}
	}

	return nullptr;
}

Engine::CSharedPtr<Engine::CSceneObject> CContentObjectSpawnPoint::SpawnFireWork(Engine::CScene* pScene, Engine::FVector3D& _SpawnPos, int type)
{
	if (!pScene) return nullptr;

	Engine::CSharedPtr<Engine::CSceneObject> pObj = nullptr;

	switch (type)
	{
		// Leader
	case 0: 
		pObj = pScene->CreateObj<Client::CFireWorkLeader>("FireWorkLeader");
		_SpawnPos = { -340.0f, -230.0f, 0.0f };
		break;
		// Type A
	case 1: 
		pObj = pScene->CreateObj<Client::CFireWorkA>("FireWorkA");
		_SpawnPos = { -340.0f, -230.0f, 0.0f };
		break;
		// Type B
	case 2: 
		pObj = pScene->CreateObj<Client::CFireWorkC>("FireWorkC");
		_SpawnPos = { -340.0f, -230.0f, 0.0f };
		break;
		// Type C
	case 3: 
		pObj = pScene->CreateObj<Client::CFireWorkB>("FireWorkB");
		_SpawnPos = { -340.0f, -250.0f, 0.0f };
		break;
	default:
	{
		return nullptr;
		break;
	}
	}

	if (pObj)
	{
		pObj->SetWorldPos(_SpawnPos);
		pObj->SetZOrder(Engine::DragonZorder::FireWork);
	}

	return pObj;
}