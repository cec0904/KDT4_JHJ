#include "pch.h"
#include "CMeshComponent.h"

// ========================================
//     필요한 Engine 헤더만
// ========================================
#include "CTransformCBuffer.h"
#include "CDevice.h"
#include "CScene.h"
#include "CCameraManager.h"

#include "CWidget.h"

#include "CMaterial.h"

USINGNAMESPACE(Engine)

CMeshComponent::CMeshComponent()
	:CSceneComponent()
{
	mRenderType = EComponentRender::Render;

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
	__super::Init();

	return TRUE;
}

BOOL CMeshComponent::Init(const char* FileName)
{
	__super::Init(FileName);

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

	// 월드 행렬 설정
	mTransformCBuffer->SetWorldMatrix(m_matWorld);

	FMatrix matView;
	FMatrix matProj;

	if (mOwnerObject->GetIsWindowCoord())
	{
		matView = DirectX::XMMatrixIdentity();

		matProj = CWidget::GetUIProjMatrix();
	}
	else
	{
		matView = mScene->GetCameraManager()->GetViewMatrix();
		matProj = mScene->GetCameraManager()->GetProjMatrix();
	}

	mTransformCBuffer->SetViewMatrix(matView);
	mTransformCBuffer->SetProjMatrix(matProj);

	//FMatrix matProj = DirectX::XMMatrixPerspectiveFovLH(DirectX::XMConvertToRadians(90.f), 1280.f / 720.f, 0.5f, 1000.f);
	//mTransformCBuffer->SetProjMatrix(matProj);

	mTransformCBuffer->UpdateBuffer();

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
