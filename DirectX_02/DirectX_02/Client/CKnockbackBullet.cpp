#include "pch.h"
#include "CKnockbackBullet.h"
#include <Engine/CStaticMeshComponent.h>
#include <Engine/CMovementComponent.h>
#include <Engine/CRotationComponent.h>
#include "CMonsterObject.h"

USINGNAMESPACE(Client)

CKnockbackBullet::CKnockbackBullet()
{
}

CKnockbackBullet::CKnockbackBullet(const CKnockbackBullet& Prototype)
{
}

CKnockbackBullet::CKnockbackBullet(CKnockbackBullet&& Prototype) noexcept
{
}

CKnockbackBullet::~CKnockbackBullet()
{
}

BOOL CKnockbackBullet::Init()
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

HRESULT CKnockbackBullet::PreUpdate(FLOAT DeltaTime)
{
	CSceneObject::PreUpdate(DeltaTime);
	FVector3D Pos = mMesh->GetWorldPosition();
	FVector3D Dir = mMesh->GetAxis(EAxis::Y);

	mTimeAcc += DeltaTime;

	switch (mState)
	{
	case KNOCKBACK_BULLET_STATE::GO:
	{
		mRange = DeltaTime / mReadyTime * mMaxRange;

		if (mTimeAcc >= mReadyTime)
		{
			mTimeAcc -= mReadyTime;


			mState = KNOCKBACK_BULLET_STATE::KNOCKBACK;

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
	case KNOCKBACK_BULLET_STATE::KNOCKBACK:
	{
		float Angle = 0.f;
		mIsPUSH = TRUE;
		//Angle = mMesh->GetWorldRotation().z;
		//Angle += mPiviotRotationSpeed * DeltaTime;
		//mMesh->SetWorldRotationZ(Angle);

		if (mTimeAcc >= mTime)
		{
			mTimeAcc = 0;
			mState = KNOCKBACK_BULLET_STATE::MAIN_TAIN;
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
	case KNOCKBACK_BULLET_STATE::MAIN_TAIN:
	{
		// PUSH 유지 시간 경과 시 종료
		mPushAcc += DeltaTime;
		if (mPushAcc >= mPushTime)
		{
			mIsPUSH = FALSE;
			// 여기서 상태를 끝내도 되고(총알 잔상 유지 등), 그대로 두어도 SetLifeTime으로 사라짐
#if defined(_DEBUG)
			COUT("PUSH 종료")
#endif
		}
		break;
	}
	}

	return S_OK;
}

HRESULT CKnockbackBullet::Update(FLOAT DeltaTime)
{
	CSceneObject::Update(DeltaTime);

	return S_OK;
}
