#pragma once
#include <Engine/CSceneObject.h>
#include "Engine/CStaticMeshComponent.h" 

BEGIN(Client)

class BulletObject : public CSceneObject
{
	friend class CScene;

protected:
	CSharedPtr<class CStaticMeshComponent> mRoot;

private:
	Engine::FVector3D mDir;
	float mSpeed = 2.0f;

protected:
	BulletObject();
	BulletObject(const BulletObject& Prototype);
	BulletObject(BulletObject&& Prototype) noexcept;
	virtual ~BulletObject();

public:
	BOOL Init() override;
	HRESULT Update(FLOAT DeltaTime) override;

private:

};
END

