#include "pch.h"
#include "CMainGame.h"

#include "CGameMap.h"
#include "CKeyMgr.h"

CMainGame* CMainGame::m_pInstance = nullptr;

CMainGame::CMainGame()
{
}

CMainGame::~CMainGame()
{
	CMainGame::Free();
}

void CMainGame::Create()
{
	m_pInstance = new CMainGame();
}

CMainGame* CMainGame::Get()
{
	assert(m_pInstance != nullptr);

	return m_pInstance;
}

void CMainGame::Delete()
{
	SAFE_DELETE(m_pInstance);
}

void CMainGame::Initialize()
{
	CGameMap::Create();
	CGameMap::Get()->Setting();

	CKeyMgr::Create();
}

void CMainGame::Update()
{
	CKeyMgr::Get()->Key_Update();
}

void CMainGame::Render()
{
	CGameMap::Get()->Render();
	CGameMap::Get()->Clear();
}

void CMainGame::Free()
{
	CGameMap::Delete();
	CKeyMgr::Delete();
}
