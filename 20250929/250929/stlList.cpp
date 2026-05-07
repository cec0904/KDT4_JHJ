/*
	자료구조 리스트
	-> 배열이랑 비슷하게 여러개의 데이터를 순서대로 담아 관리하는 구조이다. 

	배열이랑 차이점 -> 연속되지 않은 메모리이다. 
	다음 데이터의 주소값을 들고있는다. 
	중간 삽입삭제가 용이하다. 
*/

#include <iostream>
#include <list>

template<typename T>
bool mySort(T a, T b)
{
	return a > b;
}

int main()
{
	std::list<int> intList;
	//push_back 데이터를 뒤에다가 삽입한다. 
	//push_front 데이터를 앞에다가 삽입한다. 
	intList.push_back(10);
	intList.push_front(20);
	intList.push_back(40);
	intList.push_back(50);
	intList.push_back(110);
	intList.push_back(40);
	intList.push_back(30);
	intList.push_back(40);
	intList.push_back(50);
	intList.push_back(440);
	intList.push_back(50);
	intList.push_back(40);
	intList.push_back(40);


	//출력해보자 
	//[] 는 연속적인 메모리 구조를 가진 배열에서 사용할수 있다. 주소값 접근 
	//intList[0];
	//list는 반복자를 통해서 데이터를 접근해야한다. 
	//std::list<int> 반복자 선언 
	std::list<int>::iterator iter = intList.begin();
	auto iterend = intList.end();	//auto 키워드는 iter 선언할때 사용하면 유용하다. 하지만 남발하면 코드 가독성이 떨어진다. 

	for (; iter != iterend; ++iter)
	{
		std::cout << *iter << std::endl;
	}

	std::cout <<  std::endl << std::endl;
	//오름차순 정렬을 해준다. 
	intList.sort();	//기본은 오름차순 정렬이다. 
	for (iter = intList.begin(), iterend = intList.end(); iter != iterend; ++iter)
	{
		std::cout << *iter << std::endl;
	}

	std::cout << std::endl << std::endl;
	//내림차순 정렬 
	intList.sort(mySort<int>);	//다른 정렬이 하고싶으면 직접 정렬 함수를 넣어줘야한다. 

	for (iter =intList.begin(), iterend = intList.end(); iter != iterend; ++iter)
	{
		std::cout << *iter << std::endl;
	}

	//데이터 삽입
	std::cout << std::endl << std::endl;
	//데이터 삽입을 할 수 있다. 
	iter = intList.begin();
	++iter;
	iter = intList.insert(iter, 899);

	std::cout << std::endl << std::endl;
	//원하는 데이터를 전부 삭제 
	intList.remove(40);
	for (iter = intList.begin(), iterend = intList.end(); iter != iterend; ++iter)
	{
		std::cout << *iter << std::endl;
	}

	//pop_front : 맨 앞에 데이터를 지운다. 
	std::cout << std::endl << std::endl;
	std::cout << intList.size() << std::endl;
	intList.pop_front();
	std::cout << intList.size() << std::endl;
	std::cout << std::endl << std::endl;
	for (iter = intList.begin(), iterend = intList.end(); iter != iterend; ++iter)
	{
		std::cout << *iter << std::endl;
	}
	//pop_back : 맨 뒤에 데이터를 지운다. 
	intList.pop_back();

	std::cout << std::endl << std::endl;
	std::cout << intList.size() << std::endl;
	intList.clear();
	std::cout << intList.size() << std::endl;
	iter = intList.begin();
	iterend = intList.end();
	for (; iter != iterend; ++iter)
	{
		std::cout << *iter << std::endl;
	}

	return 0;
}