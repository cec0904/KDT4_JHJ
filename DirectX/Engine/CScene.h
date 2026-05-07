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
END

BEGIN(Engine)
// 월드를 구성하는 클래스이다.
class CScene
{
	friend class CSceneManager;

public:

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

	//오브젝트
	std::list<CSharedPtr<CSceneObject>> m_ObjList;

	bool mDebugQuadTree = false;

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


public:
	virtual BOOL Init();
	virtual BOOL Init(const char* FileName);
	virtual HRESULT Input(float DeltaTime);
	virtual HRESULT PreUpdate(FLOAT DeltaTime);
	virtual HRESULT Update(FLOAT DeltaTime);
	virtual HRESULT PostUpdate(FLOAT DeltaTime);
	virtual HRESULT Collision(FLOAT DeltaTime);
	virtual HRESULT PreRender(FLOAT DeltaTime);
	virtual HRESULT Render(FLOAT DeltaTime);
	virtual HRESULT PostRender(FLOAT DeltaTime);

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

		m_ObjList.push_back(Obj);
		return Obj;
	}

	template<typename T>
	T* FindObjectFromType()
	{
		auto iter = m_ObjList.begin();
		auto iterEnd = m_ObjList.end();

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
		auto iter = m_ObjList.begin();
		auto iterEnd = m_ObjList.end();

		for (; iter != iterEnd; ++iter)
		{
			if ((*iter)->GetName() == Name)
			{
				return dynamic_cast<T*>((*iter).Get());
			}
		}

		return nullptr;
	}



	template<typename T>
	void FindObjectsFromType(std::list<CSharedPtr<T>>& result)
	{
		auto iter = m_ObjList.begin();
		auto iterEnd = m_ObjList.end();

		for (; iter != iterEnd; ++iter)
		{
			T* Obj = dynamic_cast<T*>((*iter).Get());

			if (Obj)
			{
				result.push_back(Obj);
			}
		}

	}
};
END