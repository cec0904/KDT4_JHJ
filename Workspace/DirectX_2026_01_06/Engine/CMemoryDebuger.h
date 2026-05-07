#pragma once
#include <Engine/Engine_Defines.h>

BEGIN(Engine)

class CMemoryDebuger final
{
private:
	CMemoryDebuger();
	virtual ~CMemoryDebuger();

	CMemoryDebuger(const CMemoryDebuger& _Other) = delete;
	CMemoryDebuger& operator=(const CMemoryDebuger& _Other) = delete;

public:
	static void MemoryLeackCheck();
	static void MemoryAllocBreak(const LONG& _CodeNumber);

protected:

private:
};

END

