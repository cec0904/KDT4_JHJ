#pragma once
#include <Engine/CSceneObject.h>


BEGIN(Engine)
template<typename T>
class CSharedPtr;

class CStaticMeshComponent;
class CMovementComponent;
END

BEGIN(Client)
class CBulletObject : public CSceneObject
{
	friend class CScene;

protected:
	Engine::CSharedPtr<Engine::CStaticMeshComponent> mRoot;
	Engine::CSharedPtr<Engine::CMovementComponent> mMovement;

private:
	Engine::FVector3D mDir;
	float mSpeed = 500.0f;

public:
	float GetBulletSpeed() const
	{
		return mSpeed;
	}

	void SetBulletSpeed(const float& Speed)
	{
		mSpeed = Speed;
	}

protected:
	CBulletObject();
	CBulletObject(const CBulletObject& Prototype);
	CBulletObject(CBulletObject&& Prototype) noexcept;
	virtual ~CBulletObject();

public:
	BOOL Init() override;
	HRESULT Update(FLOAT DeltaTime) override;

private:

};
END

