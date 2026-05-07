#pragma once
#include "CObject.h"

BEGIN(Engine)
class CScene;
class CSceneObject;
END

BEGIN(Engine)
class CComponent : public CObject
{
	friend class CScene;
	friend class CSceneObject;

protected:
	// 오브젝트
	CScene* mScene = nullptr;
	CSceneObject* mOwnerObject = nullptr;
	std::string mName = {};

public:
	CScene* GetScene()	const
	{
		return mScene;
	}

	CSceneObject* GetOwner()	const
	{
		return mOwnerObject;
	}

	const char* GetName()	const
	{
		// c_str() 함수는 string이 가지고 있는 문자열 포인터를 반환한다.
		return mName.c_str();
	}

	void SetName(const std::string& Name)
	{
		mName = Name;
	}

protected:
	CComponent();
	CComponent(const CComponent& Obj);
	CComponent(CComponent&& Obj) noexcept;
	virtual ~CComponent();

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

	virtual CComponent* Clone();

	virtual void EraseOwner();

	virtual void EndFrame(FLOAT DeltaTime);
};
END

