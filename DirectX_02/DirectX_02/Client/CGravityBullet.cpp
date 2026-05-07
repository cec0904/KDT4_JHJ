#include "pch.h"
#include "CGravityBullet.h"
#include <Engine/CStaticMeshComponent.h>
#include <Engine/CMovementComponent.h>
#include <Engine/CRotationComponent.h>
#include "CMonsterObject.h"

USINGNAMESPACE(Client)

CGravityBullet::CGravityBullet()
	: CSceneObject()
{

}

CGravityBullet::CGravityBullet(const CGravityBullet& Prototype)
	: CSceneObject(Prototype)
{

}

CGravityBullet::CGravityBullet(CGravityBullet&& Prototype) noexcept
	: CSceneObject(Prototype)
{

}

CGravityBullet::~CGravityBullet()
{

}

BOOL CGravityBullet::Init()
{
	if (!CSceneObject::Init())
	{
		return FALSE;
	}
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

	return TRUE;
}

HRESULT CGravityBullet::PreUpdate(FLOAT DeltaTime)
{
	CSceneObject::PreUpdate(DeltaTime);
	FVector3D Pos = mMesh->GetWorldPosition();
	FVector3D Dir = mMesh->GetAxis(EAxis::Y);

	mTimeAcc += DeltaTime;

	switch (mState)
	{
	case GRAVITY_BULLET_STATE::GO:
	{
		mRange = DeltaTime / mReadyTime * mMaxRange;

		if (mTimeAcc >= mReadyTime)
		{
			mTimeAcc -= mReadyTime;

			
			mState = GRAVITY_BULLET_STATE::PULL;

			mMovement->SetMoveAxis(EAxis::NONE);

#if defined(_DEBUG)
			COUT("멈추고 유지상태로 이동")
#endif
		}
		else
		{
			CONST FLOAT fExtendSpeed = mMaxRange / mReadyTime;
			mMovement->SetMoveSpeed(fExtendSpeed);

			mMovement->SetMoveAxis(EAxis::Y);
#if defined(_DEBUG)
			COUT("가는 중")
#endif
		}

		break;
	}
	case GRAVITY_BULLET_STATE::PULL:
	{
		float Angle = 0.f;
		mIsPULL = TRUE;
		//Angle = mMesh->GetWorldRotation().z;
		//Angle += mPiviotRotationSpeed * DeltaTime;
		//mMesh->SetWorldRotationZ(Angle);

		if (mTimeAcc >= mTime)
		{
			mTimeAcc = 0;
			mState = GRAVITY_BULLET_STATE::MAIN_TAIN;
			SetLifeTime(5.f);
#if defined(_DEBUG)
			COUT("죽음 상태로 변환")
#endif
		}
		else
		{
			mRotation->SetMoveZ(mPiviotRotationSpeed);
#if defined(_DEBUG)
			COUT("도는 중")
#endif
		}
		break;
	}
	case GRAVITY_BULLET_STATE::MAIN_TAIN:
	{

		break;
	}
	}


	return S_OK;
}

HRESULT CGravityBullet::Update(FLOAT DeltaTime)
{
	CSceneObject::Update(DeltaTime);

	return S_OK;
}
