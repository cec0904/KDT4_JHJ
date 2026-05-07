#pragma once
#include <iostream>
#include <cassert>

class CSingleton
{
private:
	CSingleton() = default;
	CSingleton(const CSingleton& _Oteher) = delete;
	CSingleton(CSingleton&& _Other) = delete;
	~CSingleton() = default;
	CSingleton& operator=(const CSingleton& _Other) = delete;

public:
	static void Create();
	static CSingleton* Get();
	static void Delete();

	void Print()
	{
		std::cout << 'A' << std::endl;
	}
	
	void Print2()
	{
		std::cout << "Hi" << std::endl;
	}

	void Print3()
	{
		std::cout << "Hello World!" << std::endl;
	}

protected:
private:
	static CSingleton* m_pInstance;
};