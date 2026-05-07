#pragma once
class CMainConsoleWindow final
{
public:
	static void Create();
	static CMainConsoleWindow* Get();
	static void Delete();

	void Run();

	BOOL& GetIsSystemLoop()
	{
		return bIsSystemLoop;
	}

	void SetIsSystemLoop(const BOOL& _bIsLoop)
	{
		bIsSystemLoop = _bIsLoop;
	}

private:
	void Initialize();
	void Free();

protected:

private:
	CMainConsoleWindow();
	~CMainConsoleWindow();

private:
	static CMainConsoleWindow* m_pInstance;
	BOOL	bIsSystemLoop = FALSE;
};

