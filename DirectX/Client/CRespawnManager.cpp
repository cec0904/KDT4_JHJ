#include "pch.h"
#include "CRespawnManager.h"
#include "CMonsterObject.h"

USINGNAMESPACE(Client)
USINGNAMESPACE(Engine);

IMPLEMENT_SINGLETON(CRespawnManager)

CRespawnManager::CRespawnManager()
{

}

CRespawnManager::~CRespawnManager()
{
}

void CRespawnManager::Add(CMonsterObject* mObj)
{
	mMonsterList.emplace_back(mObj);
}
