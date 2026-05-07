/*
	stl vector 만들기 
*/

#include <iostream>
#include "MyArray.h"
#include <vector>

int main()
{
	CArray<int> myIntArr;
	myIntArr;

	CMyVector<int> m_vec = {};

	m_vec.push_back(10);
	m_vec.push_back(50);

	std::cout << m_vec.pop_back() << std::endl;

	std::cout << m_vec.size() << std::endl;

	std::cout << m_vec.empty() << std::endl;
	
	m_vec.clear();

	int b = 0;

	std::vector<int> A = {};

	A.push_back(10);
	A.push_back(5);
	A.push_back(7);

	A.clear();

	int c = 0;

	return 0;
}