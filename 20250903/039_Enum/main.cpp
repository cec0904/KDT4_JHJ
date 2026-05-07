#include <Windows.h>
#include <iostream>

#include <EnumList.h>

using namespace std;

// enum 이름이 겹쳐진다. (공적인 공간)

// 스코프 해상도 연산자를 사용해서 접근해야한다.
// 그러면 중복되는 것을 막을 수 있다.

// 개인적으로 enum 만들때는 class를 붙이는 것을 추천한다.

// 나도 enum을 쓰는 습관을 조금씩 enum class로 바꾸자!

/*enum temp01 : int
{
	t1,
	t2,
	t3
};

enum temp02 : int
{
	t1,
	t2,
	t3
};*/

int main()
{
	int iNumber = static_cast<int>(temp01::t1);

	return 0;
}