#pragma once
#include "CObj.h"

class JobSystem
{
public:
	static void Create();
	static JobSystem* Get();
	static void Delete();

public:
	void JobCreate(JOB_CREATE _Job);
	void CreatePlayer_For_LoadData();
	void Show_Info();

	CObj* Get_Player()
	{
		return m_Player;
	}

	void LevelCheckSystem();

protected:
private:
	JobSystem();
	virtual ~JobSystem();

private:

	static JobSystem* m_pInstance;
	class CObj* m_Player = nullptr;
};

