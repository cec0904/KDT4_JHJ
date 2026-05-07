#include "pch.h"

#include "CDevice.h"
#include "CDepthStencilState.h"


USINGNAMESPACE(Engine)
CDepthStencilState::CDepthStencilState()
{
	mStateType = ERenderStateType::DepthStencil;
}

CDepthStencilState::~CDepthStencilState()
{

}

bool CDepthStencilState::CreateState(
	bool DepthEnable, 
	D3D11_DEPTH_WRITE_MASK DepthWriteMask /*= D3D11_DEPTH_WRITE_MASK_ALL*/, 
	D3D11_COMPARISON_FUNC DepthFunc /*= D3D11_COMPARISON_LESS*/, 
	bool StencilEnable /*= false*/, UINT8 StencilReadMask /*= D3D11_DEFAULT_STENCIL_READ_MASK*/, 
	UINT8 StencilWriteMask /*= D3D11_DEFAULT_STENCIL_WRITE_MASK*/, 
	D3D11_DEPTH_STENCILOP_DESC FrontFace /*= { D3D11_STENCIL_OP_KEEP, D3D11_STENCIL_OP_KEEP, D3D11_STENCIL_OP_KEEP , D3D11_COMPARISON_ALWAYS }*/, 
	D3D11_DEPTH_STENCILOP_DESC BackFace /*= { D3D11_STENCIL_OP_KEEP, D3D11_STENCIL_OP_KEEP, D3D11_STENCIL_OP_KEEP, D3D11_COMPARISON_ALWAYS }*/)
{
	D3D11_DEPTH_STENCIL_DESC Desc = {};
	;
	Desc.DepthEnable = DepthEnable;
	Desc.DepthWriteMask = DepthWriteMask;
	Desc.DepthFunc = DepthFunc;
	Desc.StencilEnable = StencilEnable;
	Desc.StencilReadMask = StencilReadMask;
	Desc.StencilWriteMask = StencilWriteMask;
	Desc.FrontFace = FrontFace;
	Desc.BackFace = BackFace;

	if (FAILED(DEVICE->CreateDepthStencilState(&Desc, (ID3D11DepthStencilState**)&mState)))
	{
		return false;
	}

	return true;
}

void CDepthStencilState::SetState()
{
	//현재 디바이스에 지정된 블렌드 스테이트를 얻어온다.
	CONTEXT->OMGetDepthStencilState((ID3D11DepthStencilState**)&mPrevState, &mPrevStencilRef);

	// 사용할 블랜드 스테이트를 설정해준다.
	CONTEXT->OMSetDepthStencilState((ID3D11DepthStencilState*)mState, mStencilRef);
}

void CDepthStencilState::ResetState()
{
	// 사용할 블랜드 스테이트를 설정해준다.
	CONTEXT->OMSetDepthStencilState((ID3D11DepthStencilState*)mPrevState, mPrevStencilRef);

	//SetState 할때 Get을 이용해서 사용했기 때문에
	// 레퍼런스 카운트를 1 낮춰줘야한다. 
	SAFE_RELEASE(mPrevState);
}
