#pragma once
#include <string>

class CInfo
{
public:
	CInfo(std::string _strName, UINT _iId, UINT _iKor, UINT _iEng, UINT _iMath);

	CInfo() = default;
	virtual ~CInfo() = default;



public:
	void Print_StudentInfo();

	void Reset()
	{
		CInfo::ReCaculate();
	}

	inline void Set_Name(std::string _strName)
	{
		m_strName = _strName;
	}

	inline void Set_ID(UINT _iId)
	{
		m_iId = _iId;
	}

	inline void Set_Kor(UINT _iKor)
	{
		m_iKor = _iKor;
	}

	inline void Set_Eng(UINT _iEng)
	{
		m_iEng = _iEng;
	}

	inline void Set_Math(UINT _iMath)
	{
		m_iMath = _iMath;
	}


protected:

private:

	void ReCaculate();

	std::string m_strName = {};
	UINT	m_iId;
	UINT	m_iKor;
	UINT	m_iEng;
	UINT	m_iMath;

	UINT	m_iSum;
	FLOAT	m_fAvg;
};

