#pragma once
#include <Engine/CSceneObject.h>

BEGIN(Engine)
class CStaticMeshComponent;
END

BEGIN(Client)

class CBulletObject : public CSceneObject
{
	friend class CScene;

protected:
	Engine::CSharedPtr<Engine::CStaticMeshComponent> mRoot;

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

