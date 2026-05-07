#include "pch.h"
#include "CBulletObject.h"

#include <Engine/CStaticMeshComponent.h> 

USINGNAMESPACE(Client)

CBulletObject::CBulletObject()
	:CSceneObject()
{
}

CBulletObject::~CBulletObject()
{

}

CBulletObject::CBulletObject(const CBulletObject& Prototype)
	:CSceneObject(Prototype)
{

}

CBulletObject::CBulletObject(CBulletObject&& Prototype) noexcept
	:CSceneObject(Prototype)
{

}

BOOL CBulletObject::Init()
{
	__super::Init();

	mRoot = CreateComponent<Engine::CStaticMeshComponent>();
	mRoot->SetMesh("CenterRect");
	mRoot->SetShader("ColorMeshShader");

	mRoot->SetWorldScale(0.5f, 0.5f, 1.0f);

	SetRootComponent(mRoot);

	return TRUE;
}

HRESULT CBulletObject::Update(FLOAT DeltaTime)
{
	__super::Update(DeltaTime);

	FVector3D Pos = mRoot->GetWorldPosition();

	mRoot->SetWorldPos(Pos + mRootComponent->GetAxis(EAxis::Y) * mSpeed * DeltaTime);

	return S_OK;

}
