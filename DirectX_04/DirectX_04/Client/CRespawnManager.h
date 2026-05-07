#pragma once
#include <Engine/Engine_Defines.h>

BEGIN(Client)
class CMonsterObject;
END

BEGIN(Client)

class CRespawnManager
{
	DECLARE_SINGLETON(CRespawnManager)

public:
	std::vector<CMonsterObject*>& Get_MonsterList()
	{
		return mMonsterList;
	}

private:
	CRespawnManager();
	virtual ~CRespawnManager();

private:
	std::vector<CMonsterObject*> mMonsterList;
public:
	void Add(CMonsterObject* mObj);

};
END
