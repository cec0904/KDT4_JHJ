#include "pch.h"
#include "CMainGame.h"

#include "../050_BingoClass/CBingoMgr.h"
#include "../050_BingoClass/CTimeMgr.h"

CMainGame::CMainGame()
{
}

CMainGame::~CMainGame()
{
	CMainGame::Release();
}

void CMainGame::Initialize()
{
	CTimeMgr::Ready_SeedChange();

	CBingoMgr::Get().Ready_GameLoop();
	CBingoMgr::Get().Ready_BoardSetting();
	CBingoMgr::Get().Ready_Suffle();
}

void CMainGame::Update()
{
	while (CBingoMgr::Get().GetIsGameLoop() == true)
	{
		CBingoMgr::Get().Print_Board();
		CBingoMgr::Get().Set_InputValue();
		CBingoMgr::Get().Scan_BingoFlags();
		CBingoMgr::Get().Ready_CheckSystem();
	}
}

void CMainGame::Release()
{

}
