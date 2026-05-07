#pragma once
#include <Engine/CSceneObject.h>

BEGIN(Engine)
template <typename T>
class CSharedPtr;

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
	float mSpeed = 0.0f;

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
	virtual BOOL Init() override;
	virtual HRESULT Update(FLOAT DeltaTime) override;
};
END

