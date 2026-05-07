#include "pch.h"
#include "CRenderStateManager.h"
#include "CBlendState.h"
#include "CRasterizerState.h"
#include "CDepthStencilState.h"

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
	//CreateBlendState("AlphaBlend", true, true);
	CreateBlendState("AlphaBlend", true, false);

	AddRasterizerDesc("Rasterizer", D3D11_CULL_NONE, true);
	CreateRasterizerState("Rasterizer");

	AddRasterizerDesc("QuadTreeRasterizer", D3D11_CULL_NONE, true, true);
	CreateRasterizerState("QuadTreeRasterizer");

	CreateDepthStencilState("DepthDisable", false);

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

void CRenderStateManager::AddRasterizerDesc(const std::string& Name, D3D11_CULL_MODE CullBackEnable,
	bool DepthClipEnable)
{
	CRasterizerState* State = (CRasterizerState*)FindState(Name);

	if (!State)
	{
		State = new CRasterizerState;

		mRenderStateMap.insert(std::make_pair(Name, State));
	}

	State->SetRasterizerDesc(CullBackEnable, DepthClipEnable);
}

void CRenderStateManager::AddRasterizerDesc(const std::string& Name, D3D11_CULL_MODE CullBackEnable, bool DepthClipEnable, bool AntialiasedLineEnable)
{
	CRasterizerState* State = (CRasterizerState*)FindState(Name);

	if (!State)
	{
		State = new CRasterizerState;
		mRenderStateMap.insert(std::make_pair(Name, State));
	}

	State->SetRasterizerDesc(CullBackEnable, DepthClipEnable, AntialiasedLineEnable);
}

bool CRenderStateManager::CreateRasterizerState(const std::string& Name)
{
	CRasterizerState* State = (CRasterizerState*)FindState(Name);

	if (!State)
	{
		return false;
	}

	if (State->mState)
	{
		return false;
	}

	if (!State->CreateRasterizerState())
	{
		return false;
	}

	return true;

}

bool CRenderStateManager::CreateDepthStencilState(
	const std::string& Name, 
	bool DepthEnable, 
	D3D11_DEPTH_WRITE_MASK DepthWriteMask /*= D3D11_DEPTH_WRITE_MASK_ALL*/, 
	D3D11_COMPARISON_FUNC DepthFunc /*= D3D11_COMPARISON_LESS*/, 
	BOOL StencilEnable /*= false*/, 
	UINT8 StencilReadMask /*= D3D11_DEFAULT_STENCIL_READ_MASK*/, 
	UINT8 StencilWriteMask /*= D3D11_DEFAULT_STENCIL_WRITE_MASK*/, 
	D3D11_DEPTH_STENCILOP_DESC FrontFace /*= { D3D11_STENCIL_OP_KEEP, D3D11_STENCIL_OP_KEEP , D3D11_STENCIL_OP_KEEP , D3D11_COMPARISON_ALWAYS }*/, 
	D3D11_DEPTH_STENCILOP_DESC BackFace /*= { D3D11_STENCIL_OP_KEEP, D3D11_STENCIL_OP_KEEP , D3D11_STENCIL_OP_KEEP , D3D11_COMPARISON_ALWAYS }*/)
{
	CDepthStencilState* State = (CDepthStencilState*)FindState(Name);

	if (State)
	{
		return true;
	}

	State = new CDepthStencilState;

	if (!State->CreateState(DepthEnable, DepthWriteMask, DepthFunc, StencilEnable, StencilReadMask, StencilWriteMask, FrontFace, BackFace))
	{
		SAFE_DELETE(State);
		return false;
	}

	mRenderStateMap.insert(std::make_pair(Name, State));

	return true;
}

CRenderState* CRenderStateManager::FindState(const std::string& Name)
{
	auto iter = mRenderStateMap.find(Name);

	if (iter == mRenderStateMap.end())
	{
		return nullptr;
	}

	return iter->second;
}



