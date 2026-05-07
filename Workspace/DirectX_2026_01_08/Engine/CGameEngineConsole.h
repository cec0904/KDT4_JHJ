#pragma once
#include <string>
#include <Engine/Engine_Defines.h>

BEGIN(Engine)

class CGameEngineConsole final 
{
DECLARE_SINGLETON(CGameEngineConsole)

private:
	CGameEngineConsole();
	virtual ~CGameEngineConsole();
	

public:
	HRESULT Initialize();
	const HRESULT SetMenu(bool IsOn);
	void Free();

	void SetConsloeAllocate(const BOOL& _isAllocated);


protected:
private:
	BOOL m_IsConsoleAllocated = FALSE;
};
END