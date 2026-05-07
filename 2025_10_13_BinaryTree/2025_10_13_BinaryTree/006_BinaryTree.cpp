#include "pch.h"
#include "CBinaryTree.h"


int main()
{
    JHJ::CBinaryTree<std::string, UINT>  m_BinaryTree = {};

    m_BinaryTree.insert(std::make_pair("A", 10));
    m_BinaryTree.insert(std::make_pair("B", 20));
	m_BinaryTree.insert(std::make_pair("C", 30));

    std::pair<std::string, UINT> Result =  m_BinaryTree.find("A");

	std::cout << "키 값: " << Result.first << ", 데이터 값: " << Result.second << std::endl;


    auto iter = m_BinaryTree.begin();

    auto Enditer = m_BinaryTree.end();

    int F = 0;

    std::cout << iter->mNode->mData << std::endl;
    std::map<INT, INT> mA = {};

    

    mA.emplace(10, 10);
	mA.insert(std::make_pair(20, 20));

    auto C  = mA.find(10);

    //auto iValue = mA.find(15);

	std::map<INT, INT>::iterator iterEnd = mA.end();
    //mA.insert(std::make_pair(10, 15));


    //auto A =  m_BinaryTree.NodeFind(57);

    //std::cout << A << std::endl;

    //size_t Value = m_BinaryTree.size();




    return 0;
}
