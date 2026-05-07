#include "pch.h"
#include "CBulletObject.h"
#include <Engine/CSharedPtr.h>

#include <Engine/CStaticMeshComponent.h> 
#include <Engine/CMovementComponent.h>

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
	if (FALSE == __super::Init())
	{
		return FALSE;
	}

	mRoot = CreateComponent<Engine::CStaticMeshComponent>();
	mRoot->SetMesh("CenterRect");
	mRoot->SetShader("ColorMeshShader");

	mRoot->SetWorldScale(50.0f, 50.0f, 1.0f);

	SetRootComponent(mRoot);

	mMovement = CreateComponent<Engine::CMovementComponent>();

	mMovement->SetUpdateComponent(mRoot);
	mMovement->SetMoveAxis(EAxis::Y);
	mMovement->SetMoveSpeed(mSpeed);

	return TRUE;
}

HRESULT CBulletObject::Update(FLOAT DeltaTime)
{
	__super::Update(DeltaTime);

	//FVector3D Pos = mRoot->GetWorldPosition();

	//mRoot->SetWorldPos(Pos + mRootComponent->GetAxis(EAxis::Y) * mSpeed * DeltaTime);
	//mMovement->AddMove(mRootComponent->GetAxis(EAxis::Y));

	return S_OK;

}
