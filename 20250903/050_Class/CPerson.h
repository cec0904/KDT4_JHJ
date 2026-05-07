#pragma once
class CPerson
{
public:
	// 생성자
	CPerson()
		: m_strName({"윤영호"})
		, m_iAge(30)
	{
		std::cout << "생성자" << std::endl;
	}

	// 소멸자
	virtual ~CPerson()
	{
		std::cout << "소멸자" << std::endl;
	}

	std::string& GetName()
	{
		return m_strName;
	}

	void SetName(std::string _strName)
	{
		m_strName = _strName;
	}

	int& GetAge()
	{
		return m_iAge;
	}

	void SetAge(int _iAge)
	{
		m_iAge = _iAge;
	}

	void PrintMyInfo();

protected:

private:
	// 이름
	std::string m_strName;
	
	// 나이 
	int m_iAge;
};

