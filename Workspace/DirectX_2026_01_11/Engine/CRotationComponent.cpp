#include "pch.h"
#include "CRotationComponent.h"
#include "CSceneObject.h"

USINGNAMESPACE(Engine)

CRotationComponent::CRotationComponent()
	: CComponent()
{

}

CRotationComponent::CRotationComponent(const CRotationComponent& Prototype)
	: CComponent(Prototype)
{

}

CRotationComponent::CRotationComponent(CRotationComponent&& Prototype) noexcept
	: CComponent(Prototype)
{

}

CRotationComponent::~CRotationComponent()
{
}

void CRotationComponent::SetUpdateComponent(class CSceneComponent* Target)
{
	mUpdateComponent = Target;
}

BOOL CRotationComponent::Init()
{
	if (!CComponent::Init())
	{
		return FALSE;
	}

	return TRUE;
}
BOOL CRotationComponent::Init(const char* FileName)
{
	if (!CComponent::Init(FileName))
	{
		return FALSE;
	}

	return TRUE;
}
HRESULT CRotationComponent::PreUpdate(FLOAT DeltaTime)
{
	CComponent::PreUpdate(DeltaTime);

	if (mUpdateComponent)
	{
		if (!mUpdateComponent->IsActive())
		{
			mUpdateComponent = nullptr;
		}
		else if (mUpdateComponent->IsEnable())
		{
			// 여기서 작업 
		}
	}

	return S_OK;
}
HRESULT CRotationComponent::Update(FLOAT DeltaTime)
{
	CComponent::Update(DeltaTime);

	if (mUpdateComponent)
	{
		if (!mUpdateComponent->IsActive())
		{
			mUpdateComponent = nullptr;
		}
		else if (mUpdateComponent->IsEnable())
		{
			//회전은 정규화 안할거다 
			//회전에 Velocity는 회전 속도가 될것이다!
			if (mVelocity.Length() > 0.f)
			{
				mRotationStep = mVelocity * DeltaTime;
			}

			mUpdateComponent->AddWorldRotation(mRotationStep);
		}
	}

	return S_OK;
}
HRESULT CRotationComponent::PostUpdate(FLOAT DeltaTime)
{
	CComponent::PostUpdate(DeltaTime);

	if (mUpdateComponent)
	{
		if (!mUpdateComponent->IsActive())
		{
			mUpdateComponent = nullptr;
		}
		else if (mUpdateComponent->IsEnable())
		{
			// 여기서 작업 
		}
	}

	return S_OK;
}
HRESULT CRotationComponent::PostRender(FLOAT DeltaTime)
{
	CComponent::PostRender(DeltaTime);

	if (mUpdateComponent)
	{
		if (!mUpdateComponent->IsActive())
		{
			mUpdateComponent = nullptr;
		}
		else if (mUpdateComponent->IsEnable())
		{
			// 여기서 작업 
		}
	}

	if (mVelocityInit)
		mVelocity = FVector3D::Zero;

	mRotationStep = FVector3D::Zero;

	return S_OK;
}
CRotationComponent* CRotationComponent::Clone()
{
	return new CRotationComponent(*this);
}

void CRotationComponent::EndFrame(FLOAT DeltaTime)
{
	CComponent::EndFrame(DeltaTime);

	if (mVelocityInit)
	{
		mVelocity = FVector3D::Zero;
	}

	mRotationStep = FVector3D::Zero;
}
