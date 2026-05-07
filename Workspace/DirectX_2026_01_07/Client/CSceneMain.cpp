#include "pch.h"
#include "CSceneMain.h"

// ========================================
//     Engine 헤더
// ========================================
#include <Engine/CGameEngineStringConvert.h>
#include <Engine/CGameEngineConsole.h>
#include <Engine/CObjectSpawnPoint.h>

#include <Engine/CSoundManager.h>
#include <Engine/CAsset.h>
#include <Engine/CAssetManager.h>
#include <Engine/CSceneUIManager.h>

// ========================================
//     Client 헤더
// ========================================
#include "CPlayerObject.h"
#include "CGunnerMonster.h"
#include "CNearingMonster.h"
#include "CGameManager.h"

#include "CMainWidget.h"

USINGNAMESPACE(Client)

CSceneMain::CSceneMain()
{

}

CSceneMain::~CSceneMain()
{
	Free();
}

BOOL CSceneMain::Init()
{
	if (!CScene::Init())
	{
		ERR_MSG_BOX("CScene Init 초기화에 실패했습니다.");

		return FALSE;
	}

	::SetWindowTextW(g_hWnd, TEXT("Main 씬입니다"));

	{
		mAssetManager->CreateMaterial("Monster1");

		CMaterial* material = mAssetManager->FindMaterial("Monster1");

		material->SetPixelShader("DefaultMaterialShader");
		material->SetSamplerType(ETextureSamplerType::Linear);
		material->AddTexture("Monster1", TEXT("Texture/Porori.png"), 0);
	}

	{
		///////////// 사용할 사운드도 미리 추가한다.
		mAssetManager->LoadSound("Hit", "Effect", false, "Sound/Fire1.wav");
		
	}

	{
		ASSET_MGR->GetSoundManager()->Play("SceneMainBGM");
	}
	
	mPlayer = CreateObj<CPlayerObject>("Player");

	if (mPlayer == nullptr)
	{
		return false;
	}

	//CGunnerMonster* Monster = CreateObj<CGunnerMonster>("GunnerMonster1");
	//Monster->SetWorldPos(-400.f, 300.f);
	//Monster->SetTarget(mPlayer);

	CObjectSpawnPoint* MonsterPoint = CreateObj<CObjectSpawnPoint>("MonsterPoint1");

#pragma region 거너 몬스터 (스폰포인트 1)
	{
		MonsterPoint->SetSpawnType(EObjectSpawnType::GunnerMonster);
		MonsterPoint->SetSpawnLoopType(EObjectSpawnLoopType::Once);
		MonsterPoint->SetSpawnCountType(EObjectSpawnCountType::CountDestroy);
		MonsterPoint->SetDestroySpawnCount(false);
		MonsterPoint->SetWorldPos(400.f, 300.f);
	}
#pragma endregion 거너 몬스터 (스폰포인트 1)

	
#pragma region 거너 몬스터 (스폰포인트 2)
	/*{
		MonsterPoint = CreateObj<CObjectSpawnPoint>("MonsterPoint2");
		MonsterPoint->SetSpawnType(EObjectSpawnType::GunnerMonster);
		MonsterPoint->SetSpawnLoopType(EObjectSpawnLoopType::Loop);
		MonsterPoint->SetSpawnCountType(EObjectSpawnCountType::CountDestroy);
		MonsterPoint->SetImmediateSpawn(false);
		MonsterPoint->SetSpawnTime(5.f);
		MonsterPoint->SetDestroySpawnCount(3);
		MonsterPoint->SetWorldPos(-400.f, 300.f);
	}*/
#pragma endregion


#pragma region 거너 몬스터 (스폰포인트 3)
	/*{
		MonsterPoint = CreateObj<CObjectSpawnPoint>("MonsterPoint3");
		MonsterPoint->SetSpawnType(EObjectSpawnType::GunnerMonster);
		MonsterPoint->SetSpawnLoopType(EObjectSpawnLoopType::Loop);
		MonsterPoint->SetImmediateSpawn(false);
		MonsterPoint->SetSpawnTime(5.f);
		MonsterPoint->SetWorldPos(400.f, -300.f);
	}*/
#pragma endregion 거너 몬스터 (스폰포인트 3)

	
	
#pragma region 거너 몬스터 (스폰포인트 4)
	/*{
		MonsterPoint = CreateObj<CObjectSpawnPoint>("MonsterPoint4");
		MonsterPoint->SetSpawnType(EObjectSpawnType::GunnerMonster);
		MonsterPoint->SetSpawnLoopType(EObjectSpawnLoopType::Loop);
		MonsterPoint->SetImmediateSpawn(false);
		MonsterPoint->SetSpawnTime(3.5f);
		MonsterPoint->SetWorldPos(-400.f, -300.f);
	}*/
#pragma endregion 거너 몬스터 (스폰포인트 4)

#pragma region 근접(니어링) 몬스터 (스폰 포인트 5)
	{
		MonsterPoint = CreateObj<CObjectSpawnPoint>("MonsterPoint5");
		MonsterPoint->SetSpawnType(EObjectSpawnType::NearingMonster);
		MonsterPoint->SetSpawnLoopType(EObjectSpawnLoopType::Loop);
		MonsterPoint->SetImmediateSpawn(true);
		MonsterPoint->SetSpawnTime(10.f, true);
		MonsterPoint->SetWorldPos(200.f, 0.f);
	}
#pragma endregion 근접(니어링) 몬스터 (스폰 포인트 5)

#pragma region 구식 로직 (나중에 지울 예정)
	//CMonsterObject* ElfMonster01 = CreateObj<CGunnerMonster>("GunnerMonster");
	//ElfMonster01->SetWorldPos(-400.0f, 300.0f);
	//ElfMonster01->SetTarget(mPlayer);

	//CMonsterObject* ElfMonster02 = CreateObj<CGunnerMonster>("GunnerMonster");
	//ElfMonster02->SetWorldPos(400.0f, 300.0f);
	//ElfMonster02->SetTarget(mPlayer);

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
#pragma endregion 구식 로직 (나중에 지울 예정)

#pragma region UI
	//UI 생성
	CMainWidget* Widget = mUIManager->CreateWidget<CMainWidget>("Main");

	mUIManager->AddToViewport(Widget);

#pragma endregion UI

	return TRUE;
}

HRESULT CSceneMain::Update(FLOAT DeltaTime)
{
	CScene::Update(DeltaTime);

	return S_OK;
}

void CSceneMain::Free()
{
	ASSET_MGR->GetSoundManager()->Stop("SceneMainBGM");
}
