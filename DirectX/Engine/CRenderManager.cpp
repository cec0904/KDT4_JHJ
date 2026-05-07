#include "pch.h"

#include "CRenderManager.h"

#include "CRenderStateManager.h"


USINGNAMESPACE(Engine)

IMPLEMENT_SINGLETON(CRenderManager)

CRenderManager::CRenderManager()
{

}

CRenderManager::~CRenderManager()
{
	SAFE_DELETE(mStateManager);
}

HRESULT CRenderManager::Initialize()
{
	mStateManager = new CRenderStateManager;

	if (!mStateManager->Init())
	{
		return E_FAIL;
	}

	return S_OK;
}

void CRenderManager::Render(FLOAT DeltaTime)
{

}