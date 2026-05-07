#include "pch.h"
#include "CComponent.h"
#include "CScene.h"
#include "CSceneObject.h"

USINGNAMESPACE(Engine)

CComponent::CComponent()
{
}


CComponent::CComponent(const CComponent& Obj)
{

}
CComponent::CComponent(CComponent&& Obj) noexcept
{

}

CComponent:: ~CComponent()
{

}

BOOL CComponent::Init()
{
	return TRUE;
}

BOOL CComponent::Init(const char* FileName)
{
	return TRUE;
}

HRESULT CComponent::PreUpdate(FLOAT DeltaTime)
{
	return S_OK;
}

HRESULT CComponent::Update(FLOAT DeltaTime)
{
	return S_OK;
}

HRESULT CComponent::PostUpdate(FLOAT DeltaTime)
{
	return S_OK;
}

HRESULT CComponent::Collision(FLOAT DeltaTime)
{
	return S_OK;
}

HRESULT CComponent::PreRender(FLOAT DeltaTime)
{
	return S_OK;
}

HRESULT CComponent::Render(FLOAT DeltaTime)
{
	return S_OK;
}

HRESULT CComponent::PostRender(FLOAT DeltaTime)
{
	return S_OK;
}

CComponent* CComponent::Clone()
{
	return nullptr;
}

void CComponent::EraseOwner()
{

}

void CComponent::EndFrame(FLOAT DeltaTime)
{

}
