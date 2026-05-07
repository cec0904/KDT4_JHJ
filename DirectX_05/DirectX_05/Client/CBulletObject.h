#pragma once
#include <Engine/CSceneObject.h>

BEGIN(Engine)
template<typename T>
class CSharedPtr;

class CStaticMeshComponent;
class CMovementComponent;
class CColliderAABB2D;
class CColliderOBB2D;
END

BEGIN(Client)
class CBulletObject : public CSceneObject
{
	friend class CScene;

protected:
	Engine::CSharedPtr<Engine::CStaticMeshComponent> mRoot;
	Engine::CSharedPtr<Engine::CMovementComponent> mMovement;
	//Engine::CSharedPtr<Engine::CColliderAABB2D> mBody;
	Engine::CSharedPtr<Engine::CColliderOBB2D> mBody;

private:
	float mSpeed = 200.f;

public:
	float GetBulletSpeed() const
	{
		return mSpeed;
	}

	void SetBulletSpeed(const float& Speed)
	{
		mSpeed = Speed;
	}

	void  SetBulletCollisionProfile(const std::string& Name);

protected:
	CBulletObject();
	CBulletObject(const CBulletObject& Prototype);
	CBulletObject(CBulletObject&& Prototype) noexcept;
	virtual ~CBulletObject();

public:
	BOOL Init() override;
	HRESULT Update(FLOAT DeltaTime) override;

private:
	void CollisionBullet(const FVector3D& HitPoint, class CColliderBase* Dest);

};
END

