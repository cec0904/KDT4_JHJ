#pragma once
#include <Engine/CSceneObject.h>

BEGIN(Engine)
class CSpriteComponent;
class CColliderBase;
class CColliderOBB2D;
class CAnimation2D;
END

BEGIN(Client)
class CFireWorkLeader : public Engine::CSceneObject
{
public:
	CFireWorkLeader();
	virtual ~CFireWorkLeader();

	virtual BOOL Init() override;
	virtual HRESULT Update(FLOAT DeltaTime) override;

	void OnCollisionBegin(const Engine::FVector3D& HitPoint, Engine::CColliderBase* Dest);

protected:
	Engine::CSharedPtr<Engine::CSpriteComponent> mRenderer;
	Engine::CSharedPtr<Engine::CColliderOBB2D> mCollider;
	Engine::CAnimation2D* mAnimation = nullptr;
};
END