#pragma once
class CMainGame final
{
public:
	CMainGame();
	~CMainGame();
public:
	static void Create();
	static CMainGame* Get();
	static void Delete();

public:
	void Initialize();
	void Update();
	void Render();

	void Free();

protected:
private:
	static CMainGame* m_pInstance;
};

