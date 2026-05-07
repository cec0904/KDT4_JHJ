#include "pch.h"
#include "CMovementComponent.h"
#include "CSceneComponent.h"

USINGNAMESPACE(Engine)

CMovementComponent::CMovementComponent()
	: CComponent()
{
}

CMovementComponent::CMovementComponent(const CMovementComponent& Prototype)
	: CComponent(Prototype)
{
}

CMovementComponent::CMovementComponent(CMovementComponent&& Prototype) noexcept
	: CComponent(Prototype)
{
}

CMovementComponent::~CMovementComponent()
{
}

void CMovementComponent::SetUpdateComponent(CSceneComponent* Target)
{
	mUpdateComponent = Target;
}

BOOL CMovementComponent::Init()
{
	if (FALSE == __super::Init())
	{
		return FALSE;
	}

	return TRUE;
}
BOOL CMovementComponent::Init(const char* FileName)
{
	if (FALSE == __super::Init(FileName))
	{
		return FALSE;
	}

	return TRUE;
}
HRESULT CMovementComponent::PreUpdate(FLOAT DeltaTime)
{
	__super::PreUpdate(DeltaTime);
	
	if (NULL != mUpdateComponent)
	{
		if (FALSE == mUpdateComponent->IsActive())
		{
			mUpdateComponent = nullptr;
		}
		else if (TRUE == mUpdateComponent->IsEnable())
		{
			// 여기서 작업
		}
	}

	return S_OK;
}
HRESULT CMovementComponent::Update(FLOAT DeltaTime)
{
	__super::Update(DeltaTime);

	if (NULL != mUpdateComponent)
	{
		if (FALSE == mUpdateComponent->IsActive())
		{
			mUpdateComponent = nullptr;
		}
		else if (TRUE == mUpdateComponent->IsEnable())
		{
			if (mMoveAxis != EAxis::NONE)
			{
				mVelocity = mUpdateComponent->GetAxis(mMoveAxis);
			}

			mVelocity.Normalize();

			if (mVelocity.Length() > 0.0f)
			{
				mMoveStep = mVelocity * mSpeed * DeltaTime;
				mUpdateComponent->AddWorldPos(mMoveStep);
			}
		}
	}

	return S_OK;
}
HRESULT CMovementComponent::PostUpdate(FLOAT DeltaTime)
{
	__super::PostUpdate(DeltaTime);

	if (NULL != mUpdateComponent)
	{
		if (FALSE == mUpdateComponent->IsActive())
		{
			mUpdateComponent = nullptr;
		}
		else if (TRUE == mUpdateComponent->IsEnable())
		{
			// 여기서 작업
		}
	}
	return S_OK;
}
HRESULT CMovementComponent::PostRender(FLOAT DeltaTime)
{
	__super::PostRender(DeltaTime);

	if (NULL != mUpdateComponent)
	{
		if (FALSE == mUpdateComponent->IsActive())
		{
			mUpdateComponent = nullptr;
		}
		else if (TRUE == mUpdateComponent->IsEnable())
		{
			// 여기서 작업
		}
	}

	if (mVelocityInit == true)
	{
		mVelocity = FVector3D::Zero;
	}

	mMoveStep = FVector3D::Zero;
	

	return S_OK;
}

CMovementComponent*  CMovementComponent::Clone()
{
	return new CMovementComponent(*this);
}

void CMovementComponent::EndFrame(FLOAT DeltaTime)
{
	__super::EndFrame(DeltaTime);

	if (mVelocityInit)
	{
		mVelocity = FVector3D::Zero;
	}

	mMoveStep = FVector3D::Zero;
}
