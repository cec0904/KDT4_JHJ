#pragma once
#include <Engine/Engine_Defines.h>

BEGIN(Engine)
class CScene;
END

BEGIN(Client)
class CSceneManager
{
	DECLARE_SINGLETON(CSceneManager)

private:
	CSceneManager();
	virtual ~CSceneManager();

	CScene* mCurrentScene = nullptr;

public:
	HRESULT Initialize();
	HRESULT Input(float DeltaTime);
	HRESULT Update(float DeltaTime);
	HRESULT Collision(float DeltaTime);
	HRESULT Render(float DeltaTime);

public:
	//씬 만들기 
	template <typename T>
	T* CreateScene()
	{
		T* Scene = new T;

		if (!Scene->Init())
		{
			//Safe_Delete(Scene);
			SAFE_DELETE(Scene);
			return nullptr;
		}

		return Scene;
	}
};
END

