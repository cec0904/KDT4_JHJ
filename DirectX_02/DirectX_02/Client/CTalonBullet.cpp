#include "pch.h"
#include "CTalonBullet.h"
#include <Engine/CSharedPtr.h>
#include <Engine/CStaticMeshComponent.h>
#include <Engine/CMovementComponent.h>
#include <Engine/CRotationComponent.h>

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

		//mMesh->SetWorldPos(Pos + Dir * mRange);


		/*if (mRange <= mMaxRange)
		{

		}*/
		/*else
		{
			mMovement->SetMoveAxis(EAxis::NONE);
			COUT("멈춤")
		}*/

		if (mTimeAcc >= mReadyTime)
		{
			mTimeAcc -= mReadyTime;
			mState = eBLADESTATUS::BS_MAINTAIN;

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
	case eBLADESTATUS::BS_MAINTAIN:
	{
		float Angle = 0.f;

		//Angle = mMesh->GetWorldRotation().z;
		//Angle += mPiviotRotationSpeed * DeltaTime;
		//mMesh->SetWorldRotationZ(Angle);

		if (mTimeAcc >= mTime)
		{
			mTimeAcc = 0;
			mState = eBLADESTATUS::BS_RETUEN;

			SetLifeTime(5.f);
#if defined(_DEBUG)
			COUT("반환 상태로 변환")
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

	case eBLADESTATUS::BS_RETUEN:
	{
		// 총알 -> 타겟 으로 가는 방향 벡터가 나온다. 
		mRotation->SetVelocityInit(true);
		Dir = mTarget->GetRootComponent()->GetWorldPosition() - mMesh->GetWorldPosition();
		Dir.Normalize();
		//mMovement->SetMoveAxis(EAxis::Y);
		mMovement->SetMove(Dir);
		mMovement->SetMoveSpeed(mSpeed);
#if defined(_DEBUG)
		COUT("복귀 중")
#endif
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
