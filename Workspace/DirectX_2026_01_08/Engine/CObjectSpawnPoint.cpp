#include "pch.h"
#include "CObjectSpawnPoint.h"

#include "CSceneComponent.h"
#include "CScene.h"

#include <Client/CCupHeadGameDataBase.h>

//#include <Client/CPlayerObject.h>
//#include <Client/CGunnerMonster.h>
//#include <Client/CNearingMonster.h>
//#include <Client/CBulletObject.h>
//#include <Client/CTeacherGravityBullet.h>
//#include <Client/CTalonBullet.h>
//#include <Client/CTornadoBullet.h>

#include <Client/COnionBase.h>

#include <Client/CCarrotBase.h>

#include <Client/CCloudPlatform.h>


USINGNAMESPACE(Engine)

CObjectSpawnPoint::CObjectSpawnPoint()
	:CSceneObject()
{

}

CObjectSpawnPoint::CObjectSpawnPoint(CObjectSpawnPoint&& Prototype)
	:CSceneObject(Prototype)
{

}

CObjectSpawnPoint::CObjectSpawnPoint(const CObjectSpawnPoint& Prototype)
	:CSceneObject(Prototype)
{

}

CObjectSpawnPoint::~CObjectSpawnPoint()
{

}

BOOL CObjectSpawnPoint::Init()
{
	if (!CSceneObject::Init())
	{
		return FALSE;
	}

	mRoot = CreateComponent<CSceneComponent>();
	SetRootComponent(mRoot);

	return TRUE;
}

HRESULT CObjectSpawnPoint::Update(float DeltaTime)
{
	CSceneObject::Update(DeltaTime);

	if (mImmediateSpawn)
	{
		mImmediateSpawn = false;
		Spawn();

	}
	else
	{
		switch (mSpawnLoopType)
		{
		case EObjectSpawnLoopType::Once:	//한번만 스폰 
			if (!mSpawnObject && !mOnceSpawn)
			{
				mOnceSpawn = ComputeSpawnTime(DeltaTime, mTimerSpawnActive);
				mOnceSpawn = ComputeSpawnEObjectSpawnconditional();
			}
			break;
		case EObjectSpawnLoopType::Loop:	//반복해서 스폰 

			//시간계산 
			if (!mSpawnObject)
			{
				// 기존 코드에서 Active 인자가 빠져있어 mTimerSpawnActive를 넘겨주도록 수정 권장
				ComputeSpawnTime(DeltaTime, mTimerSpawnActive);
			}

			break;

		case EObjectSpawnLoopType::Continuous:
		{
			ComputeSpawnTime(DeltaTime, mTimerSpawnActive);
		}
		}
	}

	return S_OK;
}

void CObjectSpawnPoint::Spawn()
{
	switch (mSpawnType)
	{
	/*case EObjectSpawnType::Player:
		mSpawnObject = m_Scene->CreateObj<Client::CPlayerObject>("Player");
		break;*/
	/*case EObjectSpawnType::Bullet:
		mSpawnObject = m_Scene->CreateObj<Client::CBulletObject>("Bullet");
		break;*/
	/*case EObjectSpawnType::GravityBullet:
		mSpawnObject = m_Scene->CreateObj<Client::CTeacherGravityBullet>("GravitBullet");
		break;*/
	/*case EObjectSpawnType::TalonR:
		mSpawnObject = m_Scene->CreateObj <Client::CTalonBullet>("TalonR");
		break;*/
	/*case EObjectSpawnType::TornadoBullet:
		mSpawnObject = m_Scene->CreateObj <Client::CTornadoBullet>("TornadoBullet");
		break;*/
	/*case EObjectSpawnType::GunnerMonster:
		mSpawnObject = m_Scene->CreateObj <Client::CGunnerMonster>("GunnerMonster");
		break;*/
	/*case EObjectSpawnType::NearingMonster:
		mSpawnObject = m_Scene->CreateObj <Client::CNearingMonster>("NearingMonster");
		break;*/
	case EObjectSpawnType::Boss_Onion:
	{
		mSpawnObject = m_Scene->CreateObj <Client::COnionBase>("OnionBoss");
		mSpawnObject->SetZOrder(Engine::FarmZorder::BOSS_GROUND_BASE);

		break;
	}
	case EObjectSpawnType::Boss_Carrot:
	{
		mSpawnObject = m_Scene->CreateObj <Client::CCarrotBase>("CarrotBoss");
		mSpawnObject->SetZOrder(Engine::FarmZorder::BOSS_GROUND_BASE);

		break;
	}
	case EObjectSpawnType::CloudPlatform:
	{
		mSpawnObject = m_Scene->CreateObj<Client::CCloudPlatform>("CloudPlatform");
		mSpawnObject->SetZOrder(Engine::DragonZorder::Clound);
		break;
	}
	}

	if (mSpawnObject)
	{
		mSpawnObject->SetWorldPos(GetWorldPosition());
		mSpawnObject->SetWorldRotation(GetWorldRotation());
		mSpawnObject->SetSpawnPoint(this);

		if (mSpawnCallback)
		{
			mSpawnCallback(mSpawnObject);
		}
	}

	

	//만약 내가 EObjectSpawnCountType 이 Loop 가 아니라면 
	// 횟수를 내려주고 여차하면 SpawnPoint도 삭제해줘야한다. 
	ComputeSpawnCountType();
}

void CObjectSpawnPoint::ComputeSpawnCountType()
{
	switch (mSpawnCountType)
	{
	case EObjectSpawnCountType::OnceDestory:
		Destroy();
		break;
	case EObjectSpawnCountType::CountDestroy:
		--mDestorySpawnCount;

		if (mDestorySpawnCount <= 0)
		{
			Destroy();
		}
		break;
		// 수동으로 삭제하겠다..
	case EObjectSpawnCountType::manual:
	{
		break;
	}
	}
}

bool CObjectSpawnPoint::ComputeSpawnTime(float DeltaTime, bool Active)
{
	if (Active)
	{
		if (mSpawnTime == 0.f)
		{
			Spawn();
			return true;
		}

		//시간이 있다? 
		mTime += DeltaTime;

		if (mTime >= mSpawnTime)
		{
			mTime -= mSpawnTime;

			Spawn();

			return true;
		}

	}
	return false;
}

bool CObjectSpawnPoint::ComputeSpawnEObjectSpawnconditional()
{
	switch (mSpawnConditionalType)
	{
	case Engine::EObjectSpawnconditional::POTATO_BOSS_CLEAR:
	{
		if (Client::CCupHeadGameDataBase::DataAcess.bIsPotatoClear == true)
		{
			Spawn();

			return true;
		}
		break;
	}
	case Engine::EObjectSpawnconditional::ONION_BOSS_CLEAR:
	{
		if (Client::CCupHeadGameDataBase::DataAcess.bIsOnionClear == true)
		{
			Spawn();

			return true;
		}
		break;
	}
	default:
		break;
	}

	return false;
}










