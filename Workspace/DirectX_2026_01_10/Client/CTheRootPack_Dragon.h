#pragma once
#include <Engine/CSceneUIObject.h>

BEGIN(Engine)
template<typename T>
class CSharedPtr;

class CAnimation2D;
class CColliderOBB2D;
class CMovementComponent;
class CSceneComponent;
class CSpriteComponent;
class CColliderBase;
class CAudioComponent;
END

BEGIN(Client)
class CTheRootPack_Dragon : public CSceneUIObject
{
	friend class CScene;

public:
	CTheRootPack_Dragon();
	CTheRootPack_Dragon(const CTheRootPack_Dragon& Prototype);
	CTheRootPack_Dragon(CTheRootPack_Dragon&& Prototype) noexcept;
	virtual ~CTheRootPack_Dragon();

protected:
	Engine::CSharedPtr<Engine::CSpriteComponent> mSprite;
	Engine::CSharedPtr<Engine::CAudioComponent> mAudio;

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

	virtual CTheRootPack_Dragon* Clone() override;
	virtual HRESULT SceneDebugRender(FLOAT DeltaTime) override;

	virtual void RenderUIEnable(const bool& _Active) override;

	void PlayMenuUpSound();
};
END