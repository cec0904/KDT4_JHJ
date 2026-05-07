#pragma once

class CFightMgr
{
public:
	static void Create();
	static CFightMgr* Get();
	static void Delete();

public:
	void Fight();
	void Print_Win();
	void Print_Lose();
	void Print_Draw();

public:
	void Setting(const INT& _iType);
	void GrantMonsterToPlayerForRandomExp();
	void GrantMinsterToPlayerForRandomGold();
	INT& ComputeDamageAfterDefense(const ROLE_TYPE& _RoleType);

protected:


private:
	CFightMgr();
	virtual ~CFightMgr();
private:

	static CFightMgr* m_pInstacne;
};

