#include "pch.h"

/// <summery>
/// For Engine
/// </summery>
#include <Engine/CSharedPtr.h>
#include <Engine/CStaticMeshComponent.h>
#include <Engine/CMovementComponent.h>
#include <Engine/CRotationComponent.h>
#include <Engine/CColliderSphere2D.h>

/// <summery>
/// For Client
/// </summery>
/// 
#include "Client/Client_Enum.h"

#include "CTalonBullet.h"




USINGNAMESPACE(Client)

CTalonBullet::CTalonBullet()
{
}

CTalonBullet::CTalonBullet(const CTalonBullet& Prototype)
{
}

CTalonBullet::CTalonBullet(CTalonBullet&& Prototype) noexcept
{
}

CTalonBullet::~CTalonBullet()
{
}

BOOL CTalonBullet::Init()
{
	if (!CSceneObject::Init())
	{
		return FALSE;
	}

	mState = eBLADESTATUS::BS_EXTEND;

	mMesh = CreateComponent<CStaticMeshComponent>();
	mMesh->SetMesh("CenterRect");
	mMesh->SetShader("ColorMeshShader");

	mMesh->SetWorldScale(0.5f, 0.5f, 1.f);

	SetRootComponent(mMesh);

	mMovement = CreateComponent<Engine::CMovementComponent>();

	mMovement->SetUpdateComponent(mMesh);

	mRotation = CreateComponent<Engine::CRotationComponent>();

	mRotation->SetUpdateComponent(mMesh);
	mRotation->SetVelocityInit(false);

	this->mBody = CreateComponent<Engine::CColliderSphere2D>();

	this->mMesh->AddChild(this->mBody);

	this->mBody->SetRadius(40.0f);

	this->mBody->SetCollisionProfile("PlayerAttack");

	this->mBody->SetCollisionBeginFunc<CTalonBullet>(this, &CTalonBullet::CollisionBullet);


	return TRUE;
}

HRESULT CTalonBullet::PreUpdate(FLOAT DeltaTime)
{
	FVector3D Pos = mMesh->GetWorldPosition();
	FVector3D Dir = mMesh->GetAxis(EAxis::Y);



	mTimeAcc += DeltaTime;


	switch (mState)
	{
	case eBLADESTATUS::BS_EXTEND:
	{
		mRange = DeltaTime / mReadyTime * mMaxRange;

		if (mTimeAcc >= mReadyTime)
		{
			mTimeAcc -= mReadyTime;
			mState = eBLADESTATUS::BS_MAINTAIN;

			mMovement->SetMoveAxis(EAxis::NONE);

		}
		else
		{
			CONST FLOAT fExtendSpeed = mMaxRange / mReadyTime;
			mMovement->SetMoveSpeed(fExtendSpeed);

			mMovement->SetMoveAxis(EAxis::Y);

		}

		break;
	}
	case eBLADESTATUS::BS_MAINTAIN:
	{
		float Angle = 0.f;

		//Angle = mMesh->GetWorldRotation().z;
		//Angle += mPiviotRotationSpeed * DeltaTime;
		//mMesh->SetWorldRotationZ(Angle);

		if (mTimeAcc >= mTime)
		{
			mTimeAcc = 0;
			mState = eBLADESTATUS::BS_RETURN;

			SetLifeTime(4.f);

		}
		else
		{
			mRotation->SetMoveZ(mPivotRotationSpeed);
		}


		break;
	}

	case eBLADESTATUS::BS_RETURN:
	{
		// 총알 -> 타겟 으로 가는 방향 벡터가 나온다. 
		mRotation->SetVelocityInit(true);
		Dir = mTarget->GetRootComponent()->GetWorldPosition() - mMesh->GetWorldPosition();
		Dir.Normalize();
		//mMovement->SetMoveAxis(EAxis::Y);
		mMovement->SetMove(Dir);
		mMovement->SetMoveSpeed(mSpeed);

		//mMesh->SetWorldPos(Pos + Dir * mSpeed * DeltaTime);

		break;
	}
	}

	return S_OK;
}

HRESULT CTalonBullet::Update(FLOAT DeltaTime)
{
	CSceneObject::Update(DeltaTime);

	return S_OK;
}

void CTalonBullet::CollisionBullet(const FVector3D& HitPoint, CColliderBase* Dest)
{
	std::cout << "충돌 충" << std::endl;
	Dest->GetOwner()->Damage(1.f, this);
		
	
}
