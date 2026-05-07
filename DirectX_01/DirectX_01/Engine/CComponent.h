#pragma once
#include "CObject.h"

BEGIN(Engine)
class CComponent : public CObject
{
	friend class CScene;
	friend class CSceneObject;

protected:
	// 오브젝트
	class CScene* mScene = nullptr;
	class CSceneObject* mOwnerObject = nullptr;
	std::string mName;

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
};
END

