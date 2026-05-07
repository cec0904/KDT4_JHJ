#pragma once
#include <Engine/CSceneObject.h>
#include <Engine/CStaticMeshComponent.h>

BEGIN(Engine)
class CStaticMeshComponent;
END

BEGIN(Client)

class CTornadoBullet : public CSceneObject
{
	friend class CScene;

protected:
	Engine::CSharedPtr<Engine::CSceneComponent> mRoot;
	Engine::CSharedPtr<Engine::CSceneComponent> mPivot;
	Engine::CSharedPtr<Engine::CStaticMeshComponent> mMesh;

private:
	Engine::FVector3D mDir;
	float mSpeed = 2.0f;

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
	CTornadoBullet();
	CTornadoBullet(const CTornadoBullet& Prototype);
	CTornadoBullet(CTornadoBullet&& Prototype) noexcept;
	virtual ~CTornadoBullet();

public:
	BOOL Init() override;
	HRESULT Update(FLOAT DeltaTime) override;
};
END

