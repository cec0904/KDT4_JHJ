#pragma once
#include <Engine/Engine_Defines.h>

BEGIN(Engine)
class CSceneObject;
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
	class CInput* m_Input = nullptr;
	//카메라매니저
	class CCameraManager* mCameraManager = nullptr;

	std::list<CSharedPtr<CSceneObject>> m_ObjList;

public:
	class CInput* GetInput() const
	{
		return m_Input;
	}

	class CCameraManager* GetCameraManager() const
	{
		return mCameraManager;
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
	CSceneObject* FindObjectByName(const std::string& Name);

public:
	template<typename T>
	T* CreateObj(const std::string& Name)
	{
		T* Obj = new T;

		Obj->m_Scene = this;
		Obj->SetName(Name);

		if (!Obj->Init())
		{
			SAFE_DELETE(Obj);
			return nullptr;
		}

		m_ObjList.push_back(Obj);
		return Obj;
	}

private:
};
END