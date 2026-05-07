#pragma once
#include <ctime>
#include <random>

class TimeMgr
{
public:
	static void Create();
	static TimeMgr* Get();
	static void Delete();

public:
	void Ready_Srand_Init();

protected:

private:
	TimeMgr();
	virtual ~TimeMgr();

private:
	static TimeMgr* m_pInstance;
};

