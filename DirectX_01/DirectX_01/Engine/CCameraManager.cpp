#include "pch.h"
#include "CCameraManager.h"
#include "CCameraComponent.h"

USINGNAMESPACE(Engine)

CCameraManager::CCameraManager()
{
}

CCameraManager::~CCameraManager()
{
}

void CCameraManager::SetViewTarget(CCameraComponent* ViewTarget)
{
	mViewTarget = ViewTarget;
}

const FMatrix& CCameraManager::GetViewMatrix() const
{
	return mViewTarget->GetViewMatrix();
}
const FMatrix& CCameraManager::GetProjMatrix() const
{
	return mViewTarget->GetProjMatrix();
}

bool CCameraManager::Init()
{

	return true;
}
void CCameraManager::Update(float DeltaTime)
{
	if (mViewTarget)
	{
		if (!mViewTarget->IsActive())
		{
			mViewTarget == nullptr;
		}
	}
}