#pragma once
#include <Engine/CSceneObject.h>

BEGIN(Engine)
class CAnimation2D;
class CSpriteComponent;
class CColliderOBB2D;
END

BEGIN(Client)
class CTree_Island : public CSceneObject
{
	friend class CScene;

public:
	CTree_Island();
	CTree_Island(const CTree_Island& Prototype);
	CTree_Island(CTree_Island&& Prototype) noexcept;
	virtual ~CTree_Island();

protected:
	Engine::CSharedPtr<Engine::CSpriteComponent> mSprite;
	Engine::CSharedPtr<Engine::CColliderOBB2D> mBody;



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

	virtual CTree_Island* Clone();

public:
	virtual HRESULT SceneDebugRender(FLOAT DeltaTime) override;

};
END

