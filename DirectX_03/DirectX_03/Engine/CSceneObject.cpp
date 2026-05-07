#include "pch.h"
#include "CSceneObject.h"
#include "CScene.h"


USINGNAMESPACE(Engine)

CSceneObject::CSceneObject()
{
}

CSceneObject::CSceneObject(const CSceneObject& Obj)
{
}

CSceneObject::CSceneObject(CSceneObject&& Obj) noexcept
{
}

CSceneObject::~CSceneObject()
{
}

void CSceneObject::SetRootComponent(CSceneComponent* Root)
{
	mRootComponent = Root;
}

BOOL CSceneObject::Init()
{

	return TRUE;
}

BOOL CSceneObject::Init(const char* FileName)
{

	return TRUE;
}


HRESULT CSceneObject::PreUpdate(FLOAT DeltaTime)
{
	mRootComponent->PreUpdate(DeltaTime);

	return S_OK;
}
HRESULT CSceneObject::Update(FLOAT DeltaTime)
{
	mRootComponent->Update(DeltaTime);

	if (mLifeTime > 0)
	{
		mLifeTime -= DeltaTime;

		if (mLifeTime <= 0)
		{
			Destroy();
		}
	}

	return S_OK;
}
HRESULT CSceneObject::PostUpdate(FLOAT DeltaTime)
{
	mRootComponent->PostUpdate(DeltaTime);

	return S_OK;
}
HRESULT CSceneObject::Collision(FLOAT DeltaTime)
{
	mRootComponent->Collision(DeltaTime);

	return S_OK;
}
HRESULT CSceneObject::PreRender(FLOAT DeltaTime)
{
	mRootComponent->PreRender(DeltaTime);

	return S_OK;
}
HRESULT CSceneObject::Render(FLOAT DeltaTime)
{
	mRootComponent->Render(DeltaTime);

	return S_OK;
}
HRESULT CSceneObject::PostRender(FLOAT DeltaTime)
{
	mRootComponent->PostRender(DeltaTime);

	return S_OK;
}

CSceneObject* CSceneObject::Clone()
{
	return new CSceneObject(*this);
}