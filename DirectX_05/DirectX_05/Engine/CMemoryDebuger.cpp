#include "pch.h"
#include "CMemoryDebuger.h"

USINGNAMESPACE(Engine)

CMemoryDebuger::CMemoryDebuger()
{

}

CMemoryDebuger::~CMemoryDebuger()
{

}

void CMemoryDebuger::MemoryLeackCheck()
{
	_CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
}

void CMemoryDebuger::MemoryAllocBreak(const LONG& _CodeNumber)
{
	_CrtSetBreakAlloc(_CodeNumber);
}
