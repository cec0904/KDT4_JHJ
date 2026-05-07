#include "pch.h"
#include "CSceneManager.h"
#include <Engine/CScene.h>

#include "CTitleLevel.h"
#include "CTutorialLevel.h"
#include "COverWorldLevel.h"
#include "CFarmLevel.h"
#include "CSceneMain.h"
#include "CDragonLevel.h"
#include "CEndingLevel.h"

USINGNAMESPACE(Client)

IMPLEMENT_SINGLETON(CSceneManager)

CSceneManager::CSceneManager()
{

}

CSceneManager::~CSceneManager()
{
	SAFE_DELETE(mCurrentScene);
}

HRESULT CSceneManager::Initialize()
{
	//mCurrentScene = CreateScene<CSceneMain>();
	//mCurrentScene = CreateScene<CTitleLevel>();
	//mCurrentScene = CreateScene<CTutorialLevel>();
	//mCurrentScene = CreateScene<COverWorldLevel>();
	//mCurrentScene = CreateScene<CFarmLevel>();
	mCurrentScene = CreateScene<CDragonLevel>();
	//mCurrentScene = CreateScene<CEndingLevel>();

	if (mCurrentScene == nullptr)
	{
		ERR_MSG_BOX("씬 생성에 실패했습니다.");
		return E_FAIL;
	}

	return S_OK;
}

HRESULT CSceneManager::Input(float DeltaTime)
{

	mCurrentScene->Input(DeltaTime);

	return S_OK;
}

HRESULT CSceneManager::Update(float DeltaTime)
{
	// 씬 전환이 예약되어 있어?
	if (mNextSceneBuilder)
	{
		// 기존 씬을 밀고,
		SAFE_DELETE(mCurrentScene);

		// 예약된 Scene 주소를 넣고, 현재 씬에
		mCurrentScene = mNextSceneBuilder();

		// 예약 씬에 NULL로 초기화
		mNextSceneBuilder = nullptr;

		// 새로 생성된 씬이 nullptr 이 아니라면?
		if (mCurrentScene)
		{
			// init해주고!
			if (!mCurrentScene->Init())
			{
				SAFE_DELETE(mCurrentScene);

				ERR_MSG_BOX("mCurrentScene->Init() 실패!");

				return E_FAIL; 
			}

			//  각 씬의 카메라를 찾아 FadeIn을 실행
			CCameraObject* pNewCamera = mCurrentScene->FindObjectFromType<CCameraObject>();

			// 있으면 하고
			// 없어? 없으면 재껴야지
			if (pNewCamera)
			{
				pNewCamera->StartFadeIn();
			}
		}
	}

	// 현재 씬이 유효하다면, 생명주기 함수들을 호출합니다.
	if (mCurrentScene)
	{
		mCurrentScene->PreUpdate(DeltaTime);
		mCurrentScene->Update(DeltaTime);
		mCurrentScene->PostUpdate(DeltaTime);

	
	}

	return S_OK;
}

HRESULT CSceneManager::Collision(float DeltaTime)
{
	mCurrentScene->Collision(DeltaTime);

	return S_OK;
}

HRESULT CSceneManager::Render(float DeltaTime)
{

	mCurrentScene->Render(DeltaTime);
	mCurrentScene->SceneDebugRender(DeltaTime);

	return S_OK;
}

void CSceneManager::RenderUI(float DeltaTime)
{
	mCurrentScene->RenderUI(DeltaTime);
}

void CSceneManager::EndFrame(float DeltaTime)
{
	mCurrentScene->EndFrame(DeltaTime);
}