#include "pch.h"
#include "CSceneMain.h"
#include <Engine/CGameEngineStringConvert.h>
#include <Engine/CGameEngineConsole.h>

#include "CPlayerObject.h"
#include "CMonsterObject.h"
#include "CElfMonsterObject.h"
#include "CGoblinMonsterObject.h"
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
		return FALSE;
	}

	::SetWindowTextW(g_hWnd, TEXT("Main 씬입니다"));

	mPlayer = CreateObj<CPlayerObject>("Player");

	if (mPlayer == nullptr)
		return false;

	mElif = CreateObj<CElfMonsterObject>("ElfMonster");
	mElif->SetWorldPos(-400.f, 300.f);
	mElif->SetTarget(mPlayer);

	mGoblin = CreateObj<CGoblinMonsterObject>("GoblinMonster");
	mGoblin->SetWorldPos(400.f, 300.f);
	mGoblin->SetTarget(mPlayer);

	
	

	return TRUE;
}

HRESULT CSceneMain::Update(FLOAT DeltaTime)
{
	CScene::Update(DeltaTime);

	if (TRUE == mGoblin->GetIsAttack())
	{
		mPlayer->SubPlayerHp(1);
	}

	INT Hp = mPlayer->GetPlayerHp();

	if (Hp <= 0)
	{

		mPlayer->SetEnable(FALSE);
	}


	return E_NOTIMPL;
}
