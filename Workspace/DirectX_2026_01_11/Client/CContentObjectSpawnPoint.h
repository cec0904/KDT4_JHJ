#pragma once
#include <Engine/Engine_Defines.h>
#include "Client_Defines.h"


BEGIN(Engine)
class CScene;
class CSceneObject;
template<typename T>
class CSharedPtr;
END

BEGIN(Client)
class CCarrotilleryProjectile;
class COnionTearsProjectile;
class COnionTearsParryProjectile;
class CCarrotBeamProjectile;

class CMeteo;
class CDragonPeashotProjectile;
class CDragonPeashotParryProjectile;
class CCloudPlatform;
END

BEGIN(Client)
class CContentObjectSpawnPoint
{
public:
	CContentObjectSpawnPoint();
	virtual ~CContentObjectSpawnPoint();

	CContentObjectSpawnPoint(const CContentObjectSpawnPoint& _Other) = delete;
	CContentObjectSpawnPoint(CContentObjectSpawnPoint&& _Other) noexcept = delete;
	CContentObjectSpawnPoint& operator=(const CContentObjectSpawnPoint& _Other) = delete;
	CContentObjectSpawnPoint& operator=(CContentObjectSpawnPoint&& _Other) noexcept = delete;

public:
	/// <summary>
	/// 씬에 양파 눈물 오브젝트를 생성합니다.
	/// </summary>
	/// <param name="pScene">오브젝트를 생성할 씬에 대한 포인터.</param>
	/// <returns>생성된 씬 오브젝트에 대한 공유 포인터.</returns>
	static Engine::CSharedPtr<Engine::CSceneObject> SpawnOnionTears(Engine::CScene* pScene);

public:
	/// <summary>
	/// Carrotillery 발사체를 생성.
	/// </summary>
	/// <param name="pScene">발사체를 생성할 씬입니다.</param>
	/// <returns>생성된 Carrotillery 발사체에 대한 공유 포인터입니다.</returns>
	static Engine::CSharedPtr<Client::CCarrotilleryProjectile> SpawnCarrotillery(Engine::CScene* pScene);

	/// <summary>
	/// 당근 빔 투사체를 생성합니다.
	/// </summary>
	/// <param name="pScene">투사체를 생성할 씬입니다.</param>
	/// <param name="_SpawnPos">투사체의 생성 위치입니다.</param>
	/// <returns>생성된 당근 빔 투사체에 대한 공유 포인터입니다.</returns>
	static Engine::CSharedPtr<Client::CCarrotBeamProjectile> SpawnCarrotBeam(Engine::CScene* pScene, const Engine::FVector3D& _SpawnPos);


public:
	/// <summary>
	/// 씬에 운석을 생성합니다.
	/// </summary>
	/// <param name="pScene">운석을 생성할 씬입니다.</param>
	/// <param name="_SpawnPos">운석이 생성될 3D 위치입니다.</param>
	/// <returns>생성된 운석 씬 오브젝트에 대한 공유 포인터입니다.</returns>
	static Engine::CSharedPtr<Engine::CSceneObject> SpawnMeteor(Engine::CScene* pScene, const Engine::FVector3D& _SpawnPos);

	/// <summary>
	/// 드래곤 완두콩 발사체를 생성합니다.
	/// </summary>
	/// <param name="pScene">발사체를 생성할 씬입니다.</param>
	/// <param name="startPos">발사체의 시작 위치입니다.</param>
	/// <param name="dir">발사체의 방향 벡터입니다.</param>
	/// <param name="bIsParry">패리 가능한 발사체인지 여부입니다.</param>
	/// <returns>생성된 씬 오브젝트에 대한 공유 포인터입니다.</returns>
	static Engine::CSharedPtr<Engine::CSceneObject> SpawnDragonPeashot(Engine::CScene* pScene, const Engine::FVector3D& startPos, const Engine::FVector3D& dir, bool bIsParry);

	/// <summary>
	/// 불꽃놀이 몬스터를 생성합니다.
	/// </summary>
	/// <param name="pScene">씬 포인터</param>
	/// <param name="_SpawnPos">생성 위치</param>
	/// <param name="type">0: Leader, 1: A, 2: B, 3: C</param>
	/// <returns>생성된 객체</returns>
	static Engine::CSharedPtr<Engine::CSceneObject> SpawnFireWork(Engine::CScene* pScene, Engine::FVector3D& _SpawnPos, int type);
public:
	static std::vector<FVector2D> s_OnionSpawnPositions;
	static std::vector<FVector2D> s_CarrotSpawnPositions;
	static std::vector<FVector2D> s_CarrotBeamSpawnPositions;

};
END

