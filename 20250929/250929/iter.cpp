/*
	자료구조 : 데이터를 보관하는 방법이다.
	스택		:	후입선출
	큐		:	선입선출
	데큐		:	양쪽 끝가능!
	vector	:	가변배열!

	STL (standard Template Library) : C++에서 제공하는 표준 템플릿 라이브러리
									std namespace에 들어가있다.
									템플릿을 이용하기 때문에ㅇ 원하는 타입을 지정할수있다.

	Template : 가변인자
*/
template<typename T>
T AddFunc(T _n1, T _n2)
{
	return _n1 + _n2;
}

#include <iostream>
#include <vector>

int main()
{
	/*
		반복자 iterator : 각 요소를 차례로 방문할 수 있게 해주는 기능이다. 
		반복자이기 때문에 반복해서 요소를 차례로 방문하여 값을 얻어올 수있고 수정도 할 수 있다. 
	*/
	std::vector<int> vecInt;
	
	vecInt.resize(10);
	for (int i = 0; i < 10; ++i)
	{
		vecInt[i] = i + 1;
		vecInt.push_back((i+1) * 100);
	}
	vecInt.push_back(200);
	vecInt.push_back(200);
	vecInt.push_back(200);
	vecInt.push_back(200);
	vecInt.push_back(1200);
	vecInt.push_back(400);
	vecInt.push_back(300);
	vecInt.push_back(200);
	vecInt.push_back(2200);

	for (int i = 0; i < vecInt.size(); ++i)
	{
		std::cout << vecInt[i] << std::endl;
	}
	//배열은 메모리 접근이 바로 가능하다. ->데이터를 가져올수 있었다. 
	//하지만 자료구조에서 데이터를 가져오는 방법중 다른방법은 반복자이다. 
	//반복자는 모든 Stl에서 사용할 수 있다. 

	//begin() : 자료구조의 맨 첫번째 요소를 가리킨다. 
	std::vector<int>::iterator iter = vecInt.begin();
	//end() : 자료구조의 마지막 요소 "다음"을 가리킨다. 데이터 X
	std::vector<int>::iterator iterend = vecInt.end();
	iterend = iterend - 1;
	iterend = vecInt.end();
	//전부 순회하는것을 만들어보자 
	std::cout << std::endl;
	for (iter = vecInt.begin(); iter != iterend; ++iter)
	{
		//반복자의 +1은 다음 데이터로 넘어가라는 것이다. 
		//++iter -> 다음 데이터로 넘어가라고 하는 것이다. 
		//iter를 이용해서 데이터를 가져올때는 역참조(*)를 하면 된다.
		std::cout << *iter << std::endl;
	}
	
	/*
		reverse iterator : 역방향 반복자 
		뒤에서 부터 앞으로 반복하는 용도로 사용한다. 
	*/
	std::vector<int>::reverse_iterator riter = vecInt.rbegin();
	std::vector<int>::reverse_iterator riterEnd = vecInt.rend();

	for (; riter != riterEnd; ++riter)
	{
		std::cout << *riter << std::endl;
	}

	//상수 반복자 const iterator : 값을 수정할 수 없는 반복자 
	std::vector<int>::const_iterator citer;
	citer = vecInt.begin();
	//*citer = 100;
	iter = vecInt.begin();
	*iter = 100;

/////////////////////////////////////////////////////////////////////
	//중간에 데이터 삽입하기 
	iter = vecInt.begin();
	iter += 9;
	std::cout <<"Befor :" << *iter << std::endl;
	iter = vecInt.insert(iter, 9999);	//insert 중간에 원하는 위치에 데이터를 삽입할수 있다. (반복자를 통하여 데이터를 넣을 위치, 넣을 데이터 )
	std::cout << "after :" << *iter << std::endl;

	//지우기
	iter = vecInt.erase(iter);	//erase 해당 반복자를 삭제하는 기능이다. 삭제하고나서 다음 데이터를 가리키는 반복자를 반환한다. 
	std::cout << *iter << std::endl;

	std::cout << std::endl;
	//범위로 지울수도 있다. 
	iter = vecInt.erase(vecInt.begin(), iter);// 반복자 두개의 사이를 전부 지운다. 
	
	iterend = vecInt.end();
	for (iter = vecInt.begin(); iter != iterend; ++iter)
	{
		std::cout << *iter << std::endl;
	}
	std::cout << std::endl;
	std::cout << std::endl;

	//특정 값 지우기 
	iterend = vecInt.end();
	for (iter = vecInt.begin(); iter != iterend; ++iter)
	{
		std::cout << *iter << std::endl;
	}

	std::cout << std::endl;

	// erase의 반환값이 다음 데이터를 가리키는 반복자라는 것을 기억해야한다. 
	//그리고 삭제나 삽입시 자료구조의 end 위치가 달라지므로 매번 새로 받아와야한다. 
	for (iter = vecInt.begin(); iter != vecInt.end(); /*++iter*/)
	{
		if (*iter == 200)
		{
			iter = vecInt.erase(iter);
		}
		else
		{
			++iter;
		}
	}

	std::cout << std::endl;

	iterend = vecInt.end();
	for (iter = vecInt.begin(); iter != iterend; ++iter)
	{
		std::cout << *iter << std::endl;
	}

	return 0;
}

