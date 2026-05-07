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
#include "CSustainedDamageBullet.h"

/// <summery>
/// For Monster
/// </summery>
#include "CMonsterObject.h"

USINGNAMESPACE(Engine)
USINGNAMESPACE(Client)

CSustainedDamageBullet::CSustainedDamageBullet()
	:CSceneObject()
{

}

CSustainedDamageBullet::CSustainedDamageBullet(const CSustainedDamageBullet& Prototype)
	:CSceneObject(Prototype)
{

}

CSustainedDamageBullet::CSustainedDamageBullet(CSustainedDamageBullet&& Prototype) noexcept
	:CSceneObject(Prototype)
{

}

CSustainedDamageBullet::~CSustainedDamageBullet()
{

}

BOOL CSustainedDamageBullet::Init()
{
	if (CSceneObject::Init() == FALSE)
	{
		ERR_MSG_BOX("CSceneObject::Init(FileName) 실패!");
	}

	this->mMesh = CreateComponent<Engine::CStaticMeshComponent>();
	this->mMovement = CreateComponent<Engine::CMovementComponent>();
	this->mBody = CreateComponent<Engine::CColliderSphere2D>();
	this->mRotation = CreateComponent<Engine::CRotationComponent>();

	

	this->mMesh->SetMesh("CenterRect");
	this->mMesh->SetShader("ColorMeshShader");
	this->mMesh->SetWorldScale(50.0f, 50.0f);
	this->SetRootComponent(this->mMesh);

	this->mMesh->AddChild(this->mBody);

	this->mBody->SetRadius(mRange);
	mBody->SetCollisionProfile("PlayerAttack");
	mBody->SetCollisionOverlapFunc<CSustainedDamageBullet>(this, &CSustainedDamageBullet::CollisionBullet);



	this->mMovement->SetUpdateComponent(this->mMesh);
	this->mMovement->SetMoveAxis(EAxis::Y);
	this->mMovement->SetMoveSpeed(500.0f);

	this->mRotation->SetUpdateComponent(this->mMesh);
	this->mRotation->SetVelocityInit(false);

	return TRUE;
}

BOOL CSustainedDamageBullet::Init(const char* FileName)
{
	if (CSceneObject::Init(FileName) == FALSE)
	{
		ERR_MSG_BOX("CSceneObject::Init(FileName) 실패!");
	}

	return TRUE;
}

HRESULT CSustainedDamageBullet::PreUpdate(FLOAT DeltaTime)
{
	if (FAILED(CSceneObject::PreUpdate(DeltaTime)))
	{
		ERR_MSG_BOX("CSceneObject::PreUpdate(DeltaTime) 실패");
	}

	return S_OK;
}

HRESULT CSustainedDamageBullet::Update(FLOAT DeltaTime)
{
	if (FAILED(CSceneObject::Update(DeltaTime)))
	{
		ERR_MSG_BOX("CSceneObject::PreUpdate(DeltaTime) 실패");
	}

	this->mDistance -= this->mMovement->GetMoveDistance();

	if (this->mDistance <= 0.f)
	{
		this->mDuration -= DeltaTime;

		if ((this->mDuration) <= 0)
		{
			//총알 삭제 
			this->Destroy();
		}

		//총알이동 스탑 
		this->mMovement->SetEnable(false);
		this->mRotation->SetMoveZ(mPivotRotationSpeed);

		//this->mDamageDuration -= DeltaTime;
	}

	return S_OK;
}

void CSustainedDamageBullet::CollisionBullet(const FVector3D& HitPoint, CColliderBase* Dest)
{
	//std::cout << "Bullet Hit Collision" << std::endl;

	/*if (this->mDamageDuration <= 0)
	{
		std::cout << "충돌 충" << std::endl;
		Dest->GetOwner()->Damage(1.f, this);
		this->mDamageDuration = 1.0f;
	}*/

	 
	//Destroy();
}
