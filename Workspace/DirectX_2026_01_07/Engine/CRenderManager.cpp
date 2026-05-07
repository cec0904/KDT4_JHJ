#include "pch.h"

#include "CSceneObject.h"

#include "CRenderManager.h"

#include "CRenderState.h"
#include "CRenderStateManager.h"

#include "CSceneComponent.h"

#include "CDevice.h"

#include <Client/CSceneManager.h>


USINGNAMESPACE(Engine)

IMPLEMENT_SINGLETON(CRenderManager)

CRenderManager::CRenderManager()
{

}

CRenderManager::~CRenderManager()
{
	SAFE_DELETE(mStateManager);
}

void CRenderManager::AddRenderList(CSceneComponent* Component)
{
	mRenderList.emplace_back(Component);
}

void CRenderManager::ClearRenderList()
{
	mRenderList.clear();
}

HRESULT CRenderManager::Initialize()
{
	mStateManager = new CRenderStateManager;

	if (!mStateManager->Init())
	{
		return E_FAIL;
	}

	D3D11_SAMPLER_DESC Desc = {};

	Desc.Filter = D3D11_FILTER_ANISOTROPIC;
	//Desc.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
	//Desc.Filter = D3D11_FILTER_MIN_MAG_MIP_POINT;

	/*
	WRAP	: UV 0 ~ 1을 벗어나면 다시 0~ 1 사이로 반복한다.
	MIRROR	: UV 0 ~ 1을 벗어나면 거울에 비친것처럼 반전되어 반복한다.
	CLAMP	:  UV 0 ~ 1을 벗어나면 가장자리 픽셀 색상으로 고정된다.
	*/
	//Desc.AddressU = D3D11_TEXTURE_ADDRESS_CLAMP;
	Desc.AddressU = D3D11_TEXTURE_ADDRESS_WRAP;
	//Desc.AddressV = D3D11_TEXTURE_ADDRESS_CLAMP;
	Desc.AddressV = D3D11_TEXTURE_ADDRESS_WRAP;
	//Desc.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
	Desc.AddressW = D3D11_TEXTURE_ADDRESS_WRAP;

	//LOD 사용시 필요하다.
	//우리는 사용안할것이기에 필요없다. 
	Desc.MipLODBias = 0.f;
	Desc.MaxAnisotropy = 16;
	// 샘플링 비교 함수
	Desc.ComparisonFunc = D3D11_COMPARISON_NEVER;
	Desc.MinLOD = -FLT_MAX;
	Desc.MaxLOD = FLT_MAX;

	if (FAILED(DEVICE->CreateSamplerState(&Desc, mSampler.GetAddressOf())))
	{
		return E_FAIL;
	}

	mAlphaBlend = mStateManager->FindState("AlphaBlend");

	//mRasterizer = mStateManager->FindState("Rasterizer");
	mRasterizer = mStateManager->FindState("Rasterizer");

	mDepthDisable = mStateManager->FindState("DepthDisable");

	return S_OK;
}

void CRenderManager::Render(FLOAT DeltaTime)
{
	//정렬해주기
	switch (mRenderSortType)
	{
	case ERenderSortType::None:
	{
		break;
	}
	case ERenderSortType::Y:
	{
		if (mRenderList.size() > 1)
		{
			mRenderList.sort(CRenderManager::SortY);
		}

		break;
	}
	case ERenderSortType::ZOrder:
	{
		if (mRenderList.size() > 1)
		{
			mRenderList.sort(CRenderManager::SortZOrder);
		}
		break;
	}
	case ERenderSortType::Alpha:
	{
		if (mRenderList.size() > 1)
		{
			mRenderList.sort(CRenderManager::SortAlpha);
		}
		break;
	}
	}

	//기본 샘플러 셋팅 
	CONTEXT->PSSetSamplers(0, 1, mSampler.GetAddressOf());

	//알파블랜드 
	mAlphaBlend->SetState();

	//레스터라이저 셋팅 
	mRasterizer->SetState();

	//그리기 
	auto iter = mRenderList.begin();
	auto iterEnd = mRenderList.end();

	for (; iter != iterEnd;)
	{
		//Active
		if (!(*iter)->IsActive())
		{
			iter = mRenderList.erase(iter);
			iterEnd = mRenderList.end();
			continue;
		}
		else if (!(*iter)->IsEnable())
		{
			++iter;
			continue;
		}

		// 그려줘 
		(*iter)->PreRender(DeltaTime);

		(*iter)->Render(DeltaTime);

		(*iter)->PostRender(DeltaTime);

		++iter;
	}

	mDepthDisable->SetState();

	// UI는 여기서 그려줄 것이다!
	Client::CSceneManager::Get_Instance()->RenderUI(DeltaTime);



	mDepthDisable->ResetState();

	//알파 블랜드 종료 
	mAlphaBlend->ResetState();
	//레스터라이저 종료
	mRasterizer->ResetState();
}

bool CRenderManager::SortY(
	const CSharedPtr<CSceneComponent>& Src, 
	const CSharedPtr<CSceneComponent>& Dest)
{
	float SrcY = Src->GetWorldPosition().y - Src->GetPivot().y * Src->GetWorldScale().y;

	float DestY = Dest->GetWorldPosition().y - Dest->GetPivot().y * Dest->GetWorldScale().y;

	return SrcY < DestY;
}

// SortZOrder 함수 구현
bool CRenderManager::SortZOrder(const CSharedPtr<CSceneComponent>& Src, const CSharedPtr<CSceneComponent>& Dest)
{
	int SrcZ = Src->GetZOrder();
	int DestZ = Dest->GetZOrder();

	return SrcZ > DestZ;
}

bool CRenderManager::SortAlpha(
	const CSharedPtr<CSceneComponent>& Src,
	const CSharedPtr<CSceneComponent>& Dest)
{
	return false;
}

void CRenderManager::SceneDebugRender(FLOAT DeltaTime)
{
#ifdef _DEBUG
	if (ImGui::BeginTable("ZOrderTable", 2, ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg))
	{
		ImGui::TableSetupColumn("Z-Order");
		ImGui::TableSetupColumn("Object Name");
		ImGui::TableHeadersRow();

		std::set<const CSceneObject*> displayedObjects;

		for (const auto& pComponent : mRenderList)
		{
			if (pComponent && pComponent->GetOwner())
			{
				const CSceneObject* owner = pComponent->GetOwner();

				if (displayedObjects.find(owner) == displayedObjects.end())
				{
					ImGui::TableNextRow();
					ImGui::TableNextColumn();
					// 객체의 대표 Z-Order를 가져와서 표시
					ImGui::Text("%d", owner->GetZOrder());
					ImGui::TableNextColumn();
					ImGui::Text("%s", owner->GetName());

					displayedObjects.insert(owner);
				}
			}
		}
		ImGui::EndTable();
	}
#endif // DEBUG

	
}

