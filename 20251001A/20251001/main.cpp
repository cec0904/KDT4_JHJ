#include <string>
#include <iostream>

#include <map>	//stl tree 이다. 

/*
	비선형 자료구조 - 트리 
	=> 계층적으로 자료를 관리하는데 사용되는 자료구조 
	EX) 파일탐색기.

	루트 노드 -> 부모가 없는 노드 
	리프 노드 -> 자식이 없는 노드 
	차수 -> 자식 노드의 갯수 
	크기 -> 모든 노드의 갯수 
	깊이 -> 루트 노드로 부터 거리? 길이?
	높이 -> 트리 깊이의 최대치 
*/

#include "Tree.h"
#include "BinarySearchTree.h"

struct sAnimInfo
{
	sAnimInfo(int frame, bool bloop, std::string anim)
	{
		FRAME = frame;
		bLOOP = bloop;
		ANIMATION = anim;
	}

	int FRAME;
	bool bLOOP;
	std::string ANIMATION;
};


int main()
{
// #pragma region stl MAP
	
	// std::map<std::string, sAnimInfo> tree;
	// 
	// /*
	// 	~!!! map 에서 데이터를 insert 할때 꼭 
	// 	std::make_pair 를 이용해서 짝을 만들어서 넣어줘야한다. 
	// */
	// 
	// tree.insert(std::make_pair("Idle", sAnimInfo(5, true, "서있는 중")));
	// tree.insert(std::make_pair("walk", sAnimInfo(6, true, "뚜벅뚜벅")));
	// tree.insert(std::make_pair("run", sAnimInfo(10, true, "달리는 중")));
	// tree.insert(std::make_pair("attack", sAnimInfo(7, true, "때리는 중")));
	// tree.insert(std::make_pair("ee", sAnimInfo(7, true, "때리는 중")));
	// 
	// auto iter = tree.begin();
	// 
	// for (; iter != tree.end(); ++iter)
	// {
	// 	iter->first;	// 키 값
	// 	iter->second;	// 데이터 값
	// 	std::cout << "키값 : " << iter->first << "\t데이터 : " << iter->second.ANIMATION << std::endl;
	// }
	// 
	// iter = tree.find("dfaafaa");
	// if (iter != tree.end())
	// {
	// 	std::cout << "데이터를 찾았습니다." << std::endl;
	// 	sAnimInfo data = iter->second;
	// 	std::cout << "FRAMe 값 : " << iter->second.FRAME << "\t데이터 : " << iter->second.ANIMATION << std::endl;
	// }
	// else
	// {
	// 	std::cout << "데이터를 못 찾았습니다." << std::endl;
	// }
	// 
	// CBinaryTree<int, int> num;
	// CBinaryTree<int, int>::iterator mybiIter;
	// 
//#pragma endregion
	// 
	// CTree<int, std::string> myTree;
	// myTree.insert(1, "Root", -1);
	// myTree.insert(2, "CDrive", 1);
	// myTree.insert(3, "DDrive", 1);
	// myTree.insert(4, "User", 2);
	// myTree.insert(5, "User1", 4);
	// myTree.insert(6, "daf", 5);
	// 
	// 
	// std::cout << *myTree.find(1) << std::endl;
	// std::cout << *myTree.find(6) << std::endl;
	// 
	// myTree.clear();
	// 
	// return 0;
	CBinaryTree<int, int> A = {};

	A.insert(5, 50);
	A.insert(4, 50);
	A.insert(6, 35);
	A.insert(2, 35);
	A.insert(12, 35);

	auto iResult = A.NodeFind(2);

	return 0;
}