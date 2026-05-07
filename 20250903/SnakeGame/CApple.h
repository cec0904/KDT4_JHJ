#pragma once
class CApple
{
public:
	static CApple* Get();
	static void Create();
	static void Delete();

public:
	CApple();
	~CApple();


	void Render();
	void CreateApple();

	POSTION& GetPostion()
	{
		return m_Postion;
	}

protected:
private:
	static CApple* m_instance;

private:
	POSTION m_Postion = {};


};

