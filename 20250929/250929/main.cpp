#include "myList.h"
#include <iostream>
int main()
{
	CMyLinkedList<int> myIntList;

	myIntList.push_front(80);
	myIntList.push_front(70);
	myIntList.push_front(60);
	myIntList.push_front(50);
	myIntList.push_front(40);
	myIntList.push_front(30);
	myIntList.push_front(20);
	myIntList.push_front(10);

	myIntList.pop_front();
	myIntList.pop_back();


	CMyLinkedList<int>::iterator iter = myIntList.begin();
	++iter;
	--iter;
	iter--;
	std::cout<<*iter<<std::endl;

	iter = myIntList.begin();
	++iter;
	++iter;
	iter = myIntList.insert(iter, 10);

	myIntList.erase(iter);

	myIntList.clear();


	return 0;
}