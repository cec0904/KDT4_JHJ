#include "pch.h"

/// <summery>
/// For Engine
/// </summery>
#include <Engine/CScene.h>
#include <Engine/CMovementComponent.h>
#include <Engine/CStaticMeshComponent.h>
#include <Engine/CRotationComponent.h>

#include <Engine/CColliderOBB2D.h>
#include <Engine/CColliderSphere2D.h>

/// <summery>
/// For this
/// </summery>
#include "CPenetratingBullet.h"

/// <summery>
/// For Monster
/// </summery>
#include "CMonsterObject.h"

USINGNAMESPACE(Engine)
USINGNAMESPACE(Client)

CPenetratingBullet::CPenetratingBullet()
	:CSceneObject()
{
}

CPenetratingBullet::CPenetratingBullet(const CPenetratingBullet& Prototype)
	:CSceneObject(Prototype)
{

}

CPenetratingBullet::CPenetratingBullet(CPenetratingBullet&& Prototype) noexcept
	:CSceneObject(Prototype)
{

}

CPenetratingBullet::~CPenetratingBullet()
{

}

BOOL CPenetratingBullet::Init()
{
	if (CSceneObject::Init() == FALSE)
	{
		ERR_MSG_BOX("CSceneObject::Init(FileName) 실패!");
	}

	mMesh = CreateComponent<CStaticMeshComponent>();
	mBody = CreateComponent<CColliderSphere2D>();
	mMovement = CreateComponent<CMovementComponent>();
	mRotation = CreateComponent<CRotationComponent>();

	mMesh->SetMesh("CenterRect");
	mMesh->SetShader("ColorMeshShader");
	mMesh->SetWorldScale(0.5f, 0.5f, 1.f);

	SetRootComponent(mMesh);

	mMesh->AddChild(mBody);
	mBody->SetRadius(30.0f);
	mBody->SetCollisionProfile("PlayerAttack");
	mBody->SetCollisionBeginFunc<CPenetratingBullet>(this, &CPenetratingBullet::CollisionBullet);

	//Movement 셋팅 
	mMovement->SetUpdateComponent(mMesh);
	mMovement->SetMoveAxis(EAxis::Y);
	mMovement->SetMoveSpeed(500.f);

	// Rotation 셋팅
	this->mRotation->SetUpdateComponent(this->mMesh);
	this->mRotation->SetVelocityInit(false);


	return TRUE;
}

BOOL CPenetratingBullet::Init(const char* FileName)
{
	if (CSceneObject::Init(FileName) == FALSE)
	{
		ERR_MSG_BOX("CSceneObject::Init(FileName) 실패!");
	}

	return S_OK;
}

HRESULT CPenetratingBullet::PreUpdate(FLOAT DeltaTime)
{
	if (FAILED(CSceneObject::PreUpdate(DeltaTime)))
	{
		ERR_MSG_BOX("CSceneObject::PreUpdate(DeltaTime) 실패");
	}

	

	return S_OK;
}

HRESULT CPenetratingBullet::Update(FLOAT DeltaTime)
{
	if (FAILED(CSceneObject::Update(DeltaTime)))
	{
		ERR_MSG_BOX("CSceneObject::PreUpdate(DeltaTime) 실패");
	}

	//this->mRotation->AddMoveZ(mPivotRotationSpeed);

	

	return S_OK;
}

void CPenetratingBullet::CollisionBullet(const FVector3D& HitPoint, class CColliderBase* Dest)
{
	Dest->GetOwner()->Damage(1.f, this);
}
