#include "pch.h"
#include "CSceneManager.h"
#include "CScene.h"
#include "CSM"

USINGNAMESPACE(Engine)


CSceneManager::CSceneManager()
{

}

CSceneManager::~CSceneManager()
{
	CSceneManager::Free();
}

BOOL CSceneManager::Init()
{
	mCurrentScene = CSceneManager::CreateScene()

	return TRUE;
}

HRESULT CSceneManager::Update(FLOAT DeltaTime)
{
	return S_OK;
}

HRESULT CSceneManager::Collision(FLOAT DeltaTime)
{
	return S_OK;
}

HRESULT CSceneManager::Render()
{
	return S_OK;
}

void CSceneManager::Free()
{
	SAFE_DELETE(mCurrentScene);
}