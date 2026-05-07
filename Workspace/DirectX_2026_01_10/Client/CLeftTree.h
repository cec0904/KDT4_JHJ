#pragma once
#include <Engine/CSceneObject.h>

BEGIN(Engine)
class CAnimation2D;
class CSpriteComponent;
class CColliderOBB2D;
END

BEGIN(Client)
class CLeftTree : public CSceneObject
{
	friend class CScene;

public:
	CLeftTree();
	CLeftTree(const CLeftTree& Prototype);
	CLeftTree(CLeftTree&& Prototype) noexcept;
	virtual ~CLeftTree();

protected:
	Engine::CSharedPtr<Engine::CSpriteComponent> mSprite;
	Engine::CSharedPtr<Engine::CColliderOBB2D> mBody;

protected:
	float mOpcity = 1.0f;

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

	virtual CLeftTree* Clone();

public:
	virtual HRESULT SceneDebugRender(FLOAT DeltaTime) override;

};
END

