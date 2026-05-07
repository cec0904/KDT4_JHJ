#include "pch.h"
#include "CTimeMgr.h"

HRESULT CTimeMgr::Ready_SeedChange()
{
    srand(static_cast<UINT>(time(NULL)));

    return S_OK;
}
