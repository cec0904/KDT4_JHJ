#pragma once
class CLevel
{
public:
	CLevel();
	virtual ~CLevel();

public:
	virtual BOOL& GetGameLoop() PURE;
	virtual void SetGameLoop(const BOOL& _Loop) PURE;

	virtual void PrintDesc()
	{

	}

	virtual BOOL InputCheck()
	{
		return TRUE;
	}

protected:
	BOOL m_bIsGameLoop = FALSE;

private:
};

