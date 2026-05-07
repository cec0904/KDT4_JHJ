#pragma once
class CConsoleMgr
{
public:
	static void		Create();
	static CConsoleMgr*	Get();
	static void		Delete();

public:
	void Ready_Pause();
	void Ready_Sleep(const DWORD& _dwTime);
	void Ready_Clear();

public:
	void Ready_Show_Londing_Animation(const char* _strText);

protected:
private:
	CConsoleMgr();
	virtual ~CConsoleMgr();

private:
	static CConsoleMgr* m_pInstance;
};

