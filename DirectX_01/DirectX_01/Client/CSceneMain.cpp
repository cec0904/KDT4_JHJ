#include "pch.h"
#include "CSceneMain.h"
#include "CPlayerObject.h"
#include "CMonsterObject.h"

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

	CPlayerObject* Player = CreateObj<CPlayerObject>("Player");

	if (Player == nullptr)
		return false;

	CMonster* Monster = CreateObj<CMonster>("Monster");
	Monster->SetWorldPos(-400.f, 300.f);
	Monster->SetTarget(Player);

	CMonster* Monster1 = CreateObj<CMonster>("Monster");
	Monster1->SetWorldPos(400.f, 300.f);
	Monster1->SetTarget(Player);

	return TRUE;
}
