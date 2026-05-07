#pragma once
#include <Engine/Engine_Defines.h>
#include <Engine/CScene.h>
#include "CCameraObject.h"

BEGIN(Engine)
template<typename T>
class CSharedPtr;
class CScene;
class CSpriteComponent;
class CAnimation2D;

END

BEGIN(Client)
class CCameraObject;
END

BEGIN(Client)

class CSceneManager
{
	DECLARE_SINGLETON(CSceneManager)

private:
	CSceneManager();
	virtual ~CSceneManager();

	// 현재 씬
	CScene* mCurrentScene = nullptr;
	// 다음에 생성할 씬을 저장하는 람다 함수
	std::function<CScene* ()> mNextSceneBuilder;

	// 로드 씬
	CScene* mLoadScene = nullptr;

public:
	// 다음 씬을 예약하는 함수
	void ReserveChangeScene(std::function<CScene* ()> sceneBuilder)
	{
		mNextSceneBuilder = sceneBuilder;
	}

	CScene* GetCurrentScene()
	{
		if (mCurrentScene)
		{
			return mCurrentScene;
		}

		return nullptr;
	}

public:
	HRESULT Initialize();
	HRESULT Input(float DeltaTime);
	HRESULT Update(float DeltaTime);
	HRESULT Collision(float DeltaTime);
	HRESULT Render(float DeltaTime);

	void RenderUI(float DeltaTime);
	void EndFrame(float DeltaTime);

public:
	//씬 만들기 
	template <typename T>
	T* CreateScene()
	{
		T* Scene = new T;

		if (!Scene->Init())
		{
			SAFE_DELETE(Scene);
			return nullptr;
		}

		return Scene;
	}

public:
	//씬 만들기 
	template <typename T>
	T* CreateLoadScene()
	{
		T* Scene = new T;

		if (!Scene->Init())
		{
			SAFE_DELETE(Scene);
			return nullptr;
		}

		mLoadScene = Scene;

		return Scene;
	}

public:
	template <typename T>
	void ChangeSceneWithFade()
	{
		// 현재 씬이 있어?
		if (mCurrentScene)
		{
			// 2. 현재 씬에서 카메라를 찾고,
			// 무조건 Level에 CCameraObject가 있어야 한다.
			auto pCamera = mCurrentScene->FindObjectFromType<Client::CCameraObject>();

			if (pCamera)
			{
				// FadeOut 실행
				pCamera->StartFadeOut([this]()
					{
						// 씬 전환
						this->ReserveChangeScene([]()
							{
								return new T;
							});
					});
				return;
			}
		}

		// 5. 즉시 전환
		this->ReserveChangeScene([]()
			{
				return new T;
			});
	}

	public:
		void FadeStartEnd()
		{
			// 현재 씬이 있어?
			if (mCurrentScene)
			{
				// 2. 현재 씬에서 카메라를 찾고,
				// 무조건 Level에 CCameraObject가 있어야 한다.
				auto pCamera = mCurrentScene->FindObjectFromType<Client::CCameraObject>();

				if (pCamera)
				{
					// FadeOut 실행
					pCamera->StartOnceFadeOut();

					return;
				}
			}
		}
};
END