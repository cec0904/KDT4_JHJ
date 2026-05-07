#pragma once

#include "Engine_Defines.h"

BEGIN(Engine)

class CRenderManager
{
	DECLARE_SINGLETON(CRenderManager);

private:
	CRenderManager();
	virtual ~CRenderManager();

private:
	class CRenderStateManager* mStateManager = nullptr;

public:
	class CRenderStateManager* GetStateManager()
	{
		return mStateManager;
	}


public:
	HRESULT Initialize();
	void Render(FLOAT DeltaTime);

};

END

