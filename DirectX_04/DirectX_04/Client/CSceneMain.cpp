#include "pch.h"
#include "CSceneMain.h"

// ========================================
//     Engine 헤더
// ========================================
#include <Engine/CGameEngineStringConvert.h>
#include <Engine/CGameEngineConsole.h>
#include <Engine/CObjectSpawnPoint.h>

// ========================================
//     Client 헤더
// ========================================
#include "CPlayerObject.h"
#include "CGunnerMonster.h"
#include "CNearingMonster.h"
#include "CGameManager.h"

USINGNAMESPACE(Client)

CSceneMain::CSceneMain()
{

}

CSceneMain::~CSceneMain()
{

}

BOOL CSceneMain::Init()
{
	if (!CScene::Init())
	{
		ERR_MSG_BOX("CScene Init 초기화에 실패했습니다.");

		return FALSE;
	}

	::SetWindowTextW(g_hWnd, TEXT("Main 씬입니다"));

	mPlayer = CreateObj<CPlayerObject>("Player");

	if (mPlayer == nullptr)
	{
		return false;
	}

	CObjectSpawnPoint* MonsterPoint = CreateObj<CObjectSpawnPoint>("MonsterPoint1");
	MonsterPoint->SetSpawnType(EObjectSpawnType::GunnerMonster);
	MonsterPoint->SetSpawnLoopType(EObjectSpawnLoopType::Once);
	MonsterPoint->SetSpawnCountType(EObjectSpawnCountType::CountDestroy);
	MonsterPoint->SetDestroySpawnCount(3);
	MonsterPoint->SetWorldPos(400.f, 300.f);

	MonsterPoint = CreateObj<CObjectSpawnPoint>("MonsterPoint2");
	MonsterPoint->SetSpawnType(EObjectSpawnType::GunnerMonster);
	MonsterPoint->SetSpawnLoopType(EObjectSpawnLoopType::Loop);
	MonsterPoint->SetSpawnCountType(EObjectSpawnCountType::CountDestroy);
	MonsterPoint->SetImmediateSpawn(false);
	MonsterPoint->SetSpawnTime(5.f);
	MonsterPoint->SetDestroySpawnCount(3);
	MonsterPoint->SetWorldPos(-400.f, 300.f);
	
	//MonsterPoint = CreateObj<CObjectSpawnPoint>("MonsterPoint3");
	//MonsterPoint->SetSpawnType(EObjectSpawnType::GunnerMonster);
	//MonsterPoint->SetSpawnLoopType(EObjectSpawnLoopType::Loop);
	//MonsterPoint->SetImmediateSpawn(false);
	//MonsterPoint->SetSpawnTime(5.f);
	//MonsterPoint->SetWorldPos(400.f, -300.f);
	//
	//MonsterPoint = CreateObj<CObjectSpawnPoint>("MonsterPoint4");
	//MonsterPoint->SetSpawnType(EObjectSpawnType::GunnerMonster);
	//MonsterPoint->SetSpawnLoopType(EObjectSpawnLoopType::Loop);
	//MonsterPoint->SetImmediateSpawn(false);
	//MonsterPoint->SetSpawnTime(3.5f);
	//MonsterPoint->SetWorldPos(-400.f, -300.f);
	//
	//MonsterPoint = CreateObj<CObjectSpawnPoint>("MonsterPoint5");
	//MonsterPoint->SetSpawnType(EObjectSpawnType::NearingMonster);
	//MonsterPoint->SetSpawnLoopType(EObjectSpawnLoopType::Loop);
	//MonsterPoint->SetImmediateSpawn(true);
	//MonsterPoint->SetSpawnTime(10.f);
	//MonsterPoint->SetWorldPos(200.f, 0.f);


	// CMonsterObject* ElfMonster01 = CreateObj<CGunnerMonster>("GunnerMonster");
	// ElfMonster01->SetWorldPos(-400.0f, 300.0f);
	// ElfMonster01->SetTarget(mPlayer);
	  
	// CMonsterObject* ElfMonster02 = CreateObj<CGunnerMonster>("GunnerMonster");
	// ElfMonster02->SetWorldPos(400.0f, 300.0f);
	// ElfMonster02->SetTarget(mPlayer);

	/*mElif = CreateObj<CElfMonsterObject>("ElfMonster");
	mElif->SetWorldPos(-400.f, 300.f);
	mElif->SetTarget(mPlayer);*/


	/*mGoblin = CreateObj<CGoblinMonsterObject>("GoblinMonster");
	mGoblin->SetWorldPos(400.f, 300.f);
	mGoblin->SetTarget(mPlayer);*/

	/*CElfMonsterObject* Monster3 = CreateObj<CElfMonsterObject>("ElfMonster1");
	Monster3->SetWorldPos(400.f, -300.f);
	Monster3->SetTarget(mPlayer);

	CElfMonsterObject* Monster4 = CreateObj<CElfMonsterObject>("ElfMonster2");
	Monster4->SetWorldPos(0.f, -300.f);
	Monster4->SetTarget(mPlayer);

	CElfMonsterObject* Monster5 = CreateObj<CElfMonsterObject>("ElfMonster3");
	Monster5->SetWorldPos(200.f, -300.f);
	Monster5->SetTarget(mPlayer);

	CElfMonsterObject* Monster6 = CreateObj<CElfMonsterObject>("ElfMonster4");
	Monster6->SetWorldPos(0.f, -150.f);
	Monster6->SetTarget(mPlayer);*/

	
	

	return TRUE;
}

HRESULT CSceneMain::Update(FLOAT DeltaTime)
{
	CScene::Update(DeltaTime);

	return S_OK;
}
