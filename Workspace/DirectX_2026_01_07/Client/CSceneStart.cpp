#include "pch.h"
#include "CSceneStart.h"

#include <Engine/CSceneUIManager.h>

#include "CStartWidget.h"

USINGNAMESPACE(Engine)
USINGNAMESPACE(Client)

CSceneStart::CSceneStart()
{

}

CSceneStart::~CSceneStart()
{

}

BOOL CSceneStart::Init()
{
	if (!CScene::Init())
	{
		return FALSE;
	}


	//UI 생성
	CStartWidget* Widget = mUIManager->CreateWidget<CStartWidget>("Start");

	mUIManager->AddToViewport(Widget);

	return TRUE;
}
