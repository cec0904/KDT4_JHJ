#include "pch.h"
#include "CStaticMeshComponent.h"
#include "CShaderManager.h"
#include "CAssetManager.h"
#include "CMeshManager.h"

USINGNAMESPACE(Engine)

CStaticMeshComponent::CStaticMeshComponent()
	: CMeshComponent()
{

}

CStaticMeshComponent::CStaticMeshComponent(const CStaticMeshComponent& Prototype)
	: CMeshComponent(Prototype)
{

}

CStaticMeshComponent::CStaticMeshComponent(CStaticMeshComponent&& Prototype) noexcept
	: CMeshComponent(Prototype)
{

}

CStaticMeshComponent::~CStaticMeshComponent()
{

}

void CStaticMeshComponent::SetShader(const std::string& Name)
{
	mShader = CShaderManager::Get_Instance()->FindShader(Name);
}

void CStaticMeshComponent::SetShader(CShader* Shader)
{
	mShader = Shader;
}

void CStaticMeshComponent::SetMesh(const std::string& Name)
{
	mMesh = (CStaticMesh*)CAssetManager::Get_Instance()->Get_MeshManger()->FindMesh(Name);
}

void CStaticMeshComponent::SetMesh(CMesh* Mesh)
{
	mMesh = (CStaticMesh*)Mesh;
}

BOOL CStaticMeshComponent::Init()
{
	__super::Init();

	return TRUE;
}

BOOL CStaticMeshComponent::Init(const char* FileName)
{
	__super::Init(FileName);

	return TRUE;
}

HRESULT CStaticMeshComponent::PreUpdate(float DeltaTime)
{
	__super::PreUpdate(DeltaTime);

	return S_OK;
}

HRESULT CStaticMeshComponent::Update(float DeltaTime)
{
	__super::Update(DeltaTime);

	return S_OK;
}

HRESULT CStaticMeshComponent::PostUpdate(float DeltaTime)
{
	__super::PostUpdate(DeltaTime);

	return S_OK;
}

HRESULT CStaticMeshComponent::Collision(float DeltaTime)
{
	__super::Collision(DeltaTime);

	return S_OK;
}

HRESULT CStaticMeshComponent::PreRender(float DeltaTime)
{
	__super::PreRender(DeltaTime);

	return S_OK;
}

HRESULT CStaticMeshComponent::Render(float DeltaTime)
{
	__super::Render(DeltaTime);

	mShader->SetShader();
	mMesh->Render();

	return S_OK;
}

HRESULT CStaticMeshComponent::PostRender(float DeltaTime)
{
	__super::PostRender(DeltaTime);

	return E_NOTIMPL;
}

CStaticMeshComponent* CStaticMeshComponent::Clone()
{
	return new CStaticMeshComponent(*this);
}
