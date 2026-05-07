#pragma once
class CGameMap final
{
public:
	static void Create();
	static CGameMap* Get();
	static void	Delete();

	void Setting();
	void Clear();
	void Render();
protected:

private:
	CGameMap();
	~CGameMap();

private:
	CHAR m_Map[ROW_SIZE][COL_SIZE] = {};
	static CGameMap* m_pInstance;
};

