#include "pch.h"
#include "CMeshComponent.h"

// ========================================
//     필요한 Engine 헤더만
// ========================================
#include "CTransformCBuffer.h"
#include "CDevice.h"
#include "CScene.h"
#include "CCameraManager.h"

#include "CMaterial.h"

USINGNAMESPACE(Engine)

CMeshComponent::CMeshComponent()
	:CSceneComponent()
{
	//mTransformCBuffer = new CTransformCBuffer;
	//mTransformCBuffer->Init();
}

CMeshComponent::CMeshComponent(const CMeshComponent& Prototype)
	:CSceneComponent(Prototype)
{
	//mTransformCBuffer = Prototype.mTransformCBuffer->Clone();
}

CMeshComponent::CMeshComponent(CMeshComponent&& Prototype) noexcept
	:CSceneComponent(Prototype)
{
	//mTransformCBuffer = Prototype.mTransformCBuffer;
	//Prototype.mTransformCBuffer = nullptr;
}

CMeshComponent::~CMeshComponent()
{
	//Safe_Delete(m_TransformCBuffer);
	SAFE_DELETE(mTransformCBuffer);
}

BOOL CMeshComponent::Init()
{
	return TRUE;
}

BOOL CMeshComponent::Init(const char* FileName)
{
	return TRUE;
}

HRESULT CMeshComponent::PreUpdate(FLOAT DeltaTime)
{
	__super::PreUpdate(DeltaTime);

	return S_OK;
}
HRESULT CMeshComponent::Update(FLOAT DeltaTime)
{
	__super::Update(DeltaTime);

	return S_OK;
}
HRESULT CMeshComponent::PostUpdate(FLOAT DeltaTime)
{
	__super::PostUpdate(DeltaTime);

	return S_OK;
}
HRESULT CMeshComponent::Collision(FLOAT DeltaTime)
{
	__super::Collision(DeltaTime);

	return S_OK;
}
HRESULT CMeshComponent::PreRender(FLOAT DeltaTime)
{
	__super::PreRender(DeltaTime);

	return S_OK;
}
HRESULT CMeshComponent::Render(FLOAT DeltaTime)
{
	// 씨발... 깜빡했네..
	// 해결 완료!
	// 디버깅 찍으니까 안 돌더라...

	__super::Render(DeltaTime);

	// mTransformCBuffer->SetWorldMatrix(m_matWorld);
	// 
	// Engine::FMatrix matView;
	// Engine::FMatrix matProj;
	// matView = mScene->GetCameraManager()->GetViewMatrix();
	// matProj = mScene->GetCameraManager()->GetProjMatrix();
	// 
	// mTransformCBuffer->SetViewMatrix(matView);
	// mTransformCBuffer->SetProjMatrix(matProj);
	// 
	// //Engine::FMatrix matProj = DirectX::XMMatrixPerspectiveFovLH(DirectX::XMConvertToRadians(90.f), 1280.f / 720.f, 0.5f, 1000.f);
	// /*Engine::FMatrix matProj = DirectX::XMMatrixPerspectiveFovLH(DirectX::XMConvertToRadians(90.f), 1280.f / 720.f, 0.5f, 1000.f);
	// m_TransformCBuffer->SetProjMatrix(matProj);*/
	// 
	// mTransformCBuffer->UpdateBuffer();

	return S_OK;
}
HRESULT CMeshComponent::PostRender(FLOAT DeltaTime)
{
	__super::PostRender(DeltaTime);

	return S_OK;
}

CMeshComponent* CMeshComponent::Clone()
{
	return new CMeshComponent(*this);
}
