#pragma once
class CKeyMgr final
{
public:
	static void Create();
	static CKeyMgr* Get();
	static void Delete();
	
public:
	void Key_Update();
protected:

private:
	CKeyMgr();
	~CKeyMgr();

private:
	static CKeyMgr* m_pInstance;
};

