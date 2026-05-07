#pragma once
#include <Engine/CSceneObject.h>

BEGIN(Engine)
class CAnimation2D;
class CSpriteComponent;
class CColliderSphere2D;
END


BEGIN(Client)
class CRibby : public CSceneObject
{
	friend class CScene;

public:
	CRibby();
	CRibby(const CRibby& Prototype);
	CRibby(CRibby&& Prototype) noexcept;
	virtual ~CRibby();

protected:
	Engine::CSharedPtr<Engine::CSpriteComponent> mSprite;
	Engine::CSharedPtr<Engine::CColliderSphere2D> mBody;

	// 애니메이션 포인터
protected:
	CAnimation2D* mAnimation = nullptr;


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

	virtual CRibby* Clone();

public:
	virtual HRESULT SceneDebugRender(FLOAT DeltaTime) override;

};
END