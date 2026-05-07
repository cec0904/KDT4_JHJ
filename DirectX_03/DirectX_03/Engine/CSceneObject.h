#pragma once
#include "CObject.h"
#include "CSceneComponent.h"


BEGIN(Engine)
class CScene;
END

BEGIN(Engine)
class CSceneObject : public CObject
{
	friend class CScene;

public:
	void SetLifeTime(float LifeTime)
	{
		mLifeTime = LifeTime;
	}

protected:
	float mLifeTime = 0.0f;

	CSceneObject();
	CSceneObject(const CSceneObject& Obj);
	CSceneObject(CSceneObject&& Obj) noexcept;

	virtual ~CSceneObject();

protected:
	//1-1 어떤 씬이 나를 들고 있는지
	CScene* m_Scene = nullptr;
	//1-2 오브젝트의 이름
	std::string m_Name;
	//1-3 내가 어떤 컴포넌트를 가지고 있을것인가?
	CSharedPtr<CSceneComponent> mRootComponent;

public:
	class CSceneComponent* GetRootComponent()
	{
		return mRootComponent;
	}

	// 2-1 내가 존재하고 있는 Scene을 반환한다.
	class CScene* GetScene() const
	{
		return m_Scene;
	}

	// 2-2 오브젝트의 이름
	const char* GetName() const
	{
		return m_Name.c_str();
	}

	// 2-2 오브젝트의 이름 호출
	void SetName(const std::string& _Name)
	{
		m_Name = _Name;
	}

	void SetRootComponent(CSceneComponent* Root);

public:
	virtual BOOL Init();
	virtual BOOL Init(const char* FileName);

	virtual HRESULT PreUpdate(FLOAT DeltaTime);
	virtual HRESULT Update(FLOAT DeltaTime);
	virtual HRESULT PostUpdate(FLOAT DeltaTime);
	virtual HRESULT Collision(FLOAT DeltaTime);
	virtual HRESULT PreRender(FLOAT DeltaTime);
	virtual HRESULT Render(FLOAT DeltaTime);
	virtual HRESULT PostRender(FLOAT DeltaTime);
	virtual CSceneObject* Clone();

public:
	//컴포넌트 생성해주는 친구 
	template<typename T>
	T* CreateComponent()
	{
		T* Component = new T;

		if (!Component->Init())
		{
			SAFE_DELETE(Component);
			return nullptr;
		}
		return Component;
	}
};
END

