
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
#include <Windows.h>
#include <map>
#include <string>
#include "Tree.h"

int main()
{
	std::map<std::string, UINT> map = {};

	// map.insert(std::pair<std::string, UINT>{"A", 10});

	CTree<std::string, UINT> MyMap = {};

	MyMap.insert({ "A", 10 }, "");
	MyMap.insert({ "B", 20 }, "A");
	MyMap.insert({ "C", 15 }, "A");

	MyMap.insert({ "D", 5 }, "B");
	MyMap.insert({ "E", 7 }, "B");

	std::cout << MyMap.find("D") << std::endl;

	std::cout << MyMap.size() << std::endl;


	// std::cout << it->second << std::endl;

	MyMap.clear();


	return 0;
}