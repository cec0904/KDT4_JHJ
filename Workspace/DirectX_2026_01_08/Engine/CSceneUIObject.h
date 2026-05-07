#pragma once
#include "CSceneObject.h"

BEGIN(Engine)
class CSceneUIObject : public CSceneObject
{
public:
	CSceneUIObject();
	CSceneUIObject(const CSceneUIObject& Prototype);
	CSceneUIObject(CSceneUIObject&& Prototype) noexcept;

	virtual ~CSceneUIObject();

	// 시점 함수
public:
	virtual BOOL Init() override;
	virtual BOOL Init(const char* FileName) override;
	virtual HRESULT PreUpdate(FLOAT DeltaTime) override;
	virtual HRESULT Update(FLOAT DeltaTime) override;
	virtual HRESULT PostUpdate(FLOAT DeltaTime) override;
	virtual HRESULT Collision(FLOAT DeltaTime) override;
	virtual HRESULT PreRender(FLOAT DeltaTime) override;
	virtual HRESULT Render(FLOAT DeltaTime) override;
	virtual HRESULT PostRender(FLOAT DeltaTime) override;
	virtual CSceneUIObject* Clone() override;
	virtual HRESULT SceneDebugRender(FLOAT DeltaTime) override;


public:
	virtual void RenderUIEnable(const bool& _Active) {}
};
END

