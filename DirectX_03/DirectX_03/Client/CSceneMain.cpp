#include "pch.h"
#include "CSceneMain.h"
#include "CPlayerObject.h"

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

	CSceneObject* Obj = CreateObj<CPlayerObject>("Player");

	if (Obj == nullptr)
	{
		return FALSE;
	}


	return TRUE;
}
