#include "pch.h"
#include "BulletObject.h"

USINGNAMESPACE(Client)

BulletObject::BulletObject()
	:CSceneObject()
{
}

BulletObject::~BulletObject()
{

}

BulletObject::BulletObject(const BulletObject& Prototype)
	:CSceneObject(Prototype)
{

}

BulletObject::BulletObject(BulletObject&& Prototype) noexcept
	:CSceneObject(Prototype)
{

}

BOOL BulletObject::Init()
{
	__super::Init();

	mRoot = CreateComponent<CStaticMeshComponent>();
	mRoot->SetMesh("CenterRect");
	mRoot->SetShader("ColorMeshShader");

	mRoot->SetWorldScale(0.5f, 0.5f, 1.0f);

	SetRootComponent(mRoot);

	return TRUE;
}

HRESULT BulletObject::Update(FLOAT DeltaTime)
{
	__super::Update(DeltaTime);

	FVector3D Pos = mRoot->GetWorldPosition();

	mRoot->SetWorldPos(Pos + mRootComponent->GetAxis(EAxis::Y) * mSpeed * DeltaTime);

	return S_OK;

}
