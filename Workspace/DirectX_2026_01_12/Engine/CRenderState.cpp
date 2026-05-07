#include "pch.h"
#include "CRenderState.h"

USINGNAMESPACE(Engine)

CRenderState::CRenderState()
{
}

CRenderState::~CRenderState()
{
	SAFE_RELEASE(mState);
	SAFE_RELEASE(mPrevState);
}
