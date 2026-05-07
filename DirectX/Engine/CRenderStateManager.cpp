#include "pch.h"
#include "CRenderStateManager.h"
#include "CBlendState.h"

USINGNAMESPACE(Engine)

CRenderStateManager::CRenderStateManager()
{
}

CRenderStateManager::~CRenderStateManager()
{
	auto iter = mRenderStateMap.begin();
	auto iterEnd = mRenderStateMap.end();

	for (; iter != iterEnd; ++iter)
	{
		SAFE_DELETE(iter->second);
	}

}

bool CRenderStateManager::Init()
{
	AddBlendDesc("AlphaBlend", true, D3D11_BLEND_SRC_ALPHA,
		D3D11_BLEND_INV_SRC_ALPHA, D3D11_BLEND_OP_ADD, D3D11_BLEND_ONE, D3D11_BLEND_ZERO, D3D11_BLEND_OP_ADD, D3D11_COLOR_WRITE_ENABLE_ALL);

	// 표준 알파 블랜드를 사용하겠다.(알파 투 커버리지 사용안함(X)
	// 렌더타겟에 독립적인 블랜드를 활성화 하겠다(모든 타겟에 일시적용 X)
	CreateBlendState("AlphaBlend", true, true);

	return true;
}

void CRenderStateManager::SetBlendFactor(const std::string& Name, float r, float g, float b, float a)
{
	CBlendState* State = (CBlendState*)FindState(Name);

	if (!State)
	{
		State = new CBlendState;

		mRenderStateMap.insert(std::make_pair(Name, State));
	}

	State->SetBlendFactor(r, g, b, a);

}

void CRenderStateManager::SetSampleMaks(const std::string& Name, UINT Mask)
{
	CBlendState* State = (CBlendState*)FindState(Name);

	if (!State)
	{
		State = new CBlendState;

		mRenderStateMap.insert(std::make_pair(Name, State));
	}

	State->SetSampleMaks(Mask);
}

void CRenderStateManager::AddBlendDesc(const std::string& Name, bool Enable, D3D11_BLEND Src, D3D11_BLEND Dest,
	D3D11_BLEND_OP BlendOp, D3D11_BLEND SrcAlpha, D3D11_BLEND DestAlpha, D3D11_BLEND_OP AlphaOp,
	UINT8 RenderTargetWriteMask)
{
	CBlendState* State = (CBlendState*)FindState(Name);

	if (!State)
	{
		State = new CBlendState;

		mRenderStateMap.insert(std::make_pair(Name, State));
	}

	State->AddBlendDesc(Enable,
		Src, Dest, BlendOp,
		SrcAlpha, DestAlpha, AlphaOp,
		RenderTargetWriteMask);
}

bool CRenderStateManager::CreateBlendState(const std::string& Name, bool AlphaToCoverageEnable, bool IndependentBlendEnable)
{
	CBlendState* State = (CBlendState*)FindState(Name);

	if (!State)
	{
		return false;
	}

	if (FAILED(State->CreateState(AlphaToCoverageEnable, IndependentBlendEnable)))
	{
		SAFE_DELETE(State);
		return false;
	}

	return true;
}

class CRenderState* CRenderStateManager::FindState(const std::string& Name)
{
	auto iter = mRenderStateMap.find(Name);

	if (iter == mRenderStateMap.end())
	{
		return nullptr;
	}

	return iter->second;
}