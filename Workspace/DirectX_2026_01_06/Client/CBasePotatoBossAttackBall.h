#pragma once
#include <Engine/CSceneObject.h>

BEGIN(Engine)
class CSpriteComponent;
class CAnimation2D;
class CColliderSphere2D;
class CMovementComponent;
END

BEGIN(Client)
class CBasePotatoBossAttackBall : public CSceneObject
{
	friend class CScene;

protected:
	CBasePotatoBossAttackBall();
	CBasePotatoBossAttackBall(const CBasePotatoBossAttackBall& Prototype);
	CBasePotatoBossAttackBall(CBasePotatoBossAttackBall&& Prototype) noexcept;
	virtual ~CBasePotatoBossAttackBall();

protected:
	Engine::CSharedPtr<Engine::CSpriteComponent> mSprite;
	Engine::CSharedPtr<Engine::CColliderSphere2D> mColliderBody;
	Engine::CSharedPtr<Engine::CMovementComponent> mMovement;

	CAnimation2D* mAnimation = nullptr;

protected:
	float mSpeed = 700.f;
	float mLifeTime = 2.0f;
	FVector3D mDirection = FVector3D(-1.0f, 0.0f, 0.0f);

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


	virtual CBasePotatoBossAttackBall* Clone() override;
};
END