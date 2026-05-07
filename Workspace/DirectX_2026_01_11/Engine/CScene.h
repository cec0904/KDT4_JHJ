#pragma once
#include "Engine_Defines.h"
#include "CSceneObject.h"


BEGIN(Engine)
template <typename T>
class CSharedPtr;
class CSceneObject;
class CInput;
class CCameraManager;
class CSceneCollision;
class CSceneAssetManager;
class CSceneUIManager;
END

BEGIN(Client)
class CSceneManager;
END

BEGIN(Engine)
// 월드를 구성하는 클래스이다.
class CScene
{
	friend class CSceneManager;

public:
	INT m_SceneType = NULL;

	void		SetSceneType(CONST INT& _Type)
	{
		m_SceneType = _Type;
	}

	INT	GetSceneType()
	{
		return m_SceneType;
	}

public:
	//std::function<CScene* ()> m_NextSceneBuilder;

protected:
	CScene();
	virtual ~CScene();

protected:
	//입력
	CInput* m_Input = nullptr;
	//카메라매니저
	CCameraManager* mCameraManager = nullptr;

	//충돌
	CSceneCollision* mCollision = nullptr;

	//에셋
	CSceneAssetManager* mAssetManager = nullptr;

	// UI
	CSceneUIManager* mUIManager = nullptr;

	//오브젝트
	std::list<CSharedPtr<CSceneObject>> mObjList;


public:
	CInput* GetInput() const
	{
		return m_Input;
	}

	CCameraManager* GetCameraManager() const
	{
		return mCameraManager;
	}

	CSceneCollision* GetCollision() const
	{
		return mCollision;
	}

	CSceneAssetManager* GetAssetManager() const
	{
		return mAssetManager;
	}

	CSceneUIManager* GetUIManager() const
	{
		return mUIManager;
	}


public:
	virtual BOOL Init();
	virtual BOOL Init(const char* FileName);
	virtual HRESULT Input(FLOAT DeltaTime);
	virtual HRESULT PreUpdate(FLOAT DeltaTime);
	virtual HRESULT Update(FLOAT DeltaTime);
	virtual HRESULT PostUpdate(FLOAT DeltaTime);
	virtual HRESULT Collision(FLOAT DeltaTime);
	// virtual HRESULT PreRender(FLOAT DeltaTime);
	virtual HRESULT Render(FLOAT DeltaTime);
	// virtual HRESULT PostRender(FLOAT DeltaTime);

	virtual void RenderUI(FLOAT DeltaTime);
	virtual void EndFrame(FLOAT DeltaTime);

public:
	virtual HRESULT SceneDebugRender(FLOAT DeltaTime);
	virtual void OnFadeOutFinished();
	virtual void ProcessCSceneChangeCheck();

public:
	/// <summary>
	/// 생성된 오브젝트 리스트에서, 문자열을 이용하여, CSceneObject 반환
	/// </summary>
	/// <param name="Name">찾을 문자열</param>
	/// <returns>제일 첫 번쨰로 찾은 문자열의 CSceneObject 주소를 반환스~~~</returns>
	//CSceneObject* FindObjectByName(const std::string& Name);

public:
	template<typename T>
	T* CreateObj(const std::string& Name)
	{
		T* Obj = new T;

		Obj->m_Scene = this;
		Obj->SetName(Name);

		if (!Obj->Init())
		{
			//Safe_Delete(Obj);
			SAFE_DELETE(Obj);
			return nullptr;
		}

		mObjList.push_back(Obj);
		return Obj;
	}

	template<typename T>
	T* FindObjectFromType()
	{
		auto iter = mObjList.begin();
		auto iterEnd = mObjList.end();

		for (; iter != iterEnd; ++iter)
		{
			T* Obj = dynamic_cast<T*>((*iter).Get());

			if (Obj)
			{
				return Obj;
			}
		}
		return nullptr;
	}

	//오브젝트 이름으로 찾아오자.
	template<typename T>
	T* FindObjectFromName(const std::string& Name)
	{
		auto iter = mObjList.begin();
		auto iterEnd = mObjList.end();

		for (; iter != iterEnd; ++iter)
		{
			if ((*iter)->GetName() == Name)
			{
				return dynamic_cast<T*>((*iter).Get());
			}
		}

		return nullptr;
	}


	/// <summary>
	/// 특정 타입의 객체들을 목록에서 찾아 결과 매개변수에 담아서 주는 템플릿
	/// </summary>
	/// <typeparam name="T">검색할 객체의 타입.</typeparam>
	/// <param name="result">발견된 객체들을 담을 리스트 참조 모음</param>
	template<typename T>
	void FindObjectsFromType(std::list<CSharedPtr<T>>& result)
	{
		auto iter = mObjList.begin();
		auto iterEnd = mObjList.end();

		for (; iter != iterEnd; ++iter)
		{
			//T* Obj = dynamic_cast<T*>((*iter).Get());
			T* Obj = dynamic_cast<T*>(static_cast<CSceneObject*>((*iter).Get()));

			if (Obj)
			{
				result.push_back(Obj);
			}
		}

	}
};
END