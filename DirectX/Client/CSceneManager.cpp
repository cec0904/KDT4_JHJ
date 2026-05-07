#include "pch.h"
#include "CSceneManager.h"
#include <Engine/CScene.h>

#include "CSceneMain.h"
#include "CTitleLevel.h"

USINGNAMESPACE(Client)

IMPLEMENT_SINGLETON(CSceneManager)

CSceneManager::CSceneManager()
{

}

CSceneManager::~CSceneManager()
{
	//Safe_Delete(mCurrentScene);
	SAFE_DELETE(mCurrentScene);
}

HRESULT CSceneManager::Initialize()
{
	//mCurrentScene = CreateScene<CSceneMain>();
	mCurrentScene = CreateScene<CTitleLevel>();

	if (mCurrentScene == nullptr)
	{
		ERR_MSG_BOX("씬 생성에 실패했습니다.");

		return E_FAIL;
	}


	OutputDebugStringW(L"----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- \r ");
	OutputDebugStringW(L"                                                                    Scene Manager Init() Sucess! \r ");
	OutputDebugStringW(L"----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- \r ");
	return S_OK;
}

HRESULT CSceneManager::Input(float DeltaTime)
{
	mCurrentScene->Input(DeltaTime);

	return S_OK;
}

HRESULT CSceneManager::Update(float DeltaTime)
{
	mCurrentScene->PreUpdate(DeltaTime);

	mCurrentScene->Update(DeltaTime);

	mCurrentScene->PostUpdate(DeltaTime);

	return S_OK;
}

HRESULT CSceneManager::Collision(float DeltaTime)
{
	mCurrentScene->Collision(DeltaTime);

	return S_OK;
}

HRESULT CSceneManager::Render(float DeltaTime)
{
	mCurrentScene->PreRender(DeltaTime);

	mCurrentScene->Render(DeltaTime);

	mCurrentScene->PostRender(DeltaTime);


	return S_OK;
}


