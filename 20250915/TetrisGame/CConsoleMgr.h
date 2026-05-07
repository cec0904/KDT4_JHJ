#pragma once
class CConsoleMgr final
{
public:
	static void Create();
	static CConsoleMgr* Get();
	static void Delete();

public:
	void Ready_Pause();
	void Ready_Clear();
	void Ready_Hide_Cursor(const bool& _bIsShowCursor);

protected:
private:
	CConsoleMgr();
	~CConsoleMgr();

private:
	static CConsoleMgr* m_pInstance;
};

