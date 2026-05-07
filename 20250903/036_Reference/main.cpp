#include <Windows.h>
#include <iostream>

using namespace std;

// 보내주는 데이터량이 적으면, 레퍼런스로 사용하면 편하고 좋다.
// 하지만, 데이터량이 커지면, 포인터가 적게 사용하기 때문에 포인터가 더 좋다.

// 기본 변수에 또 다른 이름을 만들어 주는 문법이다.


// 레퍼런스는 메모리를 공유하기 때문에 그냥 쓰면 된다.
void Set_Change100(_Inout_ int& _rn, _Inout_opt_ int* _pn = NULL)
{
	if (_pn != nullptr)
	{
		// 포인터
		(*_pn) = 100;
	}

	//레퍼런스
	_rn = 100;
}


int main()
{
	int iNumber = 0;

	// 레퍼런스도 선언과 동시에 바로 초기화가 필수이다.
	// 또한 재할당이 안된다.(약간 스토커 느낌이라고 생각하면 됨)
	int& refNumber = iNumber;

	Set_Change100(refNumber);

	std::cout << refNumber << std::endl;

	printf("iNumber의 주소 : %x\n", &iNumber);
	printf("refNumber의 주소 : %x\n", &refNumber);


	return 0;
}