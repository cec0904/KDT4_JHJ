#pragma once
class CTime
{
public:
	static void Create();
	static CTime* Get();
	static void Delete();

public:
	void Ready_Delay_Time(const INT& _iTimeValue);

protected:

private:
	CTime();
	~CTime();

private:
	static CTime* m_pInstance;
};

