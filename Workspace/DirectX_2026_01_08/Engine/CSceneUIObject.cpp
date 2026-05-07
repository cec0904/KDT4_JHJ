#include "pch.h"
#include "CSceneUIObject.h"

USINGNAMESPACE(Engine)

Engine::CSceneUIObject::CSceneUIObject()
{

}

Engine::CSceneUIObject::CSceneUIObject(const CSceneUIObject& Prototype)
{

}

Engine::CSceneUIObject::CSceneUIObject(CSceneUIObject&& Prototype) noexcept
{

}

Engine::CSceneUIObject::~CSceneUIObject()
{

}

BOOL CSceneUIObject::Init()
{
	__super::Init();

	SetWindowCoord(true);

	return TRUE;
}

BOOL CSceneUIObject::Init(const char* FileName)
{
	__super::Init(FileName);

	SetWindowCoord(true);

	return TRUE;
}

HRESULT CSceneUIObject::Collision(FLOAT DeltaTime)
{
	__super::Collision(DeltaTime);

	return S_OK;
}

HRESULT CSceneUIObject::Update(FLOAT DeltaTime)
{
	__super::Update(DeltaTime);


	return S_OK;
}

HRESULT CSceneUIObject::PreUpdate(FLOAT DeltaTime)
{
	__super::PreUpdate(DeltaTime);

	return S_OK;
}

HRESULT CSceneUIObject::PostUpdate(FLOAT DeltaTime)
{
	__super::PostUpdate(DeltaTime);

	return S_OK;
}

HRESULT CSceneUIObject::PreRender(FLOAT DeltaTime)
{
	__super::PreRender(DeltaTime);

	return S_OK;
}

HRESULT CSceneUIObject::Render(FLOAT DeltaTime)
{
	__super::Render(DeltaTime);

	return S_OK;
}

HRESULT CSceneUIObject::PostRender(FLOAT DeltaTime)
{
	__super::PostRender(DeltaTime);

	return S_OK;
}

Engine::CSceneUIObject* CSceneUIObject::Clone()
{
	return new CSceneUIObject(*this);
}

HRESULT CSceneUIObject::SceneDebugRender(FLOAT DeltaTime)
{
	__super::SceneDebugRender(DeltaTime);

	return S_OK;
}












