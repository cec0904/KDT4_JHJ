#include "pch.h"
#include "CGameEngineRandom.h"

USINGNAMESPACE(Engine)

CGameEngineRandom CGameEngineRandom::MainRandom;

CGameEngineRandom::CGameEngineRandom()
	:MtGen(std::chrono::system_clock::to_time_t(std::chrono::system_clock::now()))
{

}

CGameEngineRandom::~CGameEngineRandom()
{

}
