#pragma once
#include <Engine/CSceneObject.h>
#include <Engine/CGameEngineCooldownTimer.h>

#include "CCupHeadGameDataBase.h"
#include "Client_Defines.h"

BEGIN(Engine)
class CGameEngineCooldownTimer;
class CSpriteComponent;
class CAnimation2D;
class CColliderBase;
class CColliderOBB2D;
class CStateManager;
END

BEGIN(Client)
class CEndingBook : public CSceneObject
{
	friend class CScene;

protected:
	CEndingBook();
	CEndingBook(const CEndingBook& Prototype);
	CEndingBook(CEndingBook&& Prototype) noexcept;
	virtual ~CEndingBook();

protected:
	Engine::CSharedPtr<Engine::CSceneComponent> mRoot;

	Engine::CSharedPtr<Engine::CSpriteComponent> mSprite;
	Engine::CSharedPtr<Engine::CSpriteComponent> mButton;

protected:
	Engine::CAnimation2D* mAnimation = nullptr;
	Engine::CAnimation2D* mButtonAnimation = nullptr;

	std::unique_ptr<Engine::CStateManager> mStateManager;

public:
	virtual BOOL Init() override;
	virtual BOOL Init(const char* FileName) override;

public:
	virtual HRESULT PreUpdate(FLOAT DeltaTime) override;
	virtual HRESULT Update(FLOAT DeltaTime) override;
	virtual HRESULT PostUpdate(FLOAT DeltaTime) override;

public:
	virtual HRESULT PreRender(FLOAT DeltaTime) override;
	virtual HRESULT Render(FLOAT DeltaTime) override;
	virtual HRESULT PostRender(FLOAT DeltaTime) override;

public:
	virtual CEndingBook* Clone();

public:
	virtual HRESULT SceneDebugRender(FLOAT DeltaTime) override;

public:
	void StateManagerBeginPlay();


public:
	void	OnState_Book_p12_Enter();

	void	OnState_Book_p12_Turn_Enter();
	void	OnState_Book_p12_Turn_Update(const bool& DeltaTime);
	void	OnState_Book_p12_Turn_Exit();

	void	OnState_Book_p12b_Turn_Enter();
	void	OnState_Book_p12b_Turn_Update(const bool& DeltaTime);
	void	OnState_Book_p12b_Turn_Exit();

	void	OnState_Book_p13_Turn_Enter();
	void	OnState_Book_p13_Turn_Update(const bool& DeltaTime);
	void	OnState_Book_p13_Turn_Exit();

	void	OnState_Book_p14_Turn_Enter();
	void	OnState_Book_p14_Turn_Update(const bool& DeltaTime);
	void	OnState_Book_p14_Turn_Exit();

	void	OnState_Book_p15_Turn_Enter();
	void	OnState_Book_p15_Turn_Update(const bool& DeltaTime);
	void	OnState_Book_p15_Turn_Exit();

	void	OnState_Book_p16_Turn_Enter();
	void	OnState_Book_p16_Turn_Update(const bool& DeltaTime);
	void	OnState_Book_p16_Turn_Exit();

	void	OnState_Book_Outro_Enter();
	void	OnState_Book_Outro_Update(const bool& DeltaTime);
	void	OnState_Book_Outro_Exit();
};
END

