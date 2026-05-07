#include "pch.h"

/// <summery>
/// For Engine
/// </summery>
#include <Engine/CStaticMeshComponent.h>
#include <Engine/CMovementComponent.h>
#include <Engine/CRotationComponent.h>

/// <summery>
/// For Client
/// </summery>
#include "CKnockbackBullet.h"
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
		}
		else
		{
			CONST FLOAT fExtendSpeed = mMaxRange / mReadyTime;
			mMovement->SetMoveSpeed(fExtendSpeed);
			mMovement->SetMoveAxis(EAxis::Y);
		}
		break;
	}
	case KNOCKBACK_BULLET_STATE::KNOCKBACK:
	{
		mIsPUSH = TRUE;

		if (mTimeAcc >= mTime)
		{
			mTimeAcc = 0;
			mState = KNOCKBACK_BULLET_STATE::MAIN_TAIN;
			SetLifeTime(2.f);
		}
		else
		{
			mRotation->SetMoveZ(mPiviotRotationSpeed);
		}
		break;
	}
	case KNOCKBACK_BULLET_STATE::MAIN_TAIN:
	{
		mPushAcc += DeltaTime;
		if (mPushAcc >= mPushTime)
		{
			mIsPUSH = FALSE;
		}
		break;
	}
	}

	return S_OK;
}

HRESULT CKnockbackBullet::Update(FLOAT DeltaTime)
{
	CSceneObject::Update(DeltaTime);

	// 범위 내 모든 몬스터를 밀어내기
	if (mIsPUSH)
	{
		// 씬에서 모든 오브젝트 가져오기
		for (auto& target : mTargets)
		{
			if (!target || !target->IsActive() || !target->IsEnable())
				continue;

			// 범위 체크
			if (IsInRange(target.Get()))
			{
				const FVector3D targetPos = target->GetWorldPosition();
				const FVector3D bulletPos = mMesh->GetWorldPosition();

				// 밀자~
				FVector3D dir = targetPos - bulletPos;
				if (dir.Length() > 1.f)
				{
					dir.Normalize();
					const FLOAT pushSpeed = 50.0f;
					target->SetWorldPos(targetPos + dir * pushSpeed * DeltaTime);
				}
			}
		}
	}

	return S_OK;
}
