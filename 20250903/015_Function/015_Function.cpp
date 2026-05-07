#include "pch.h"

/*
* Function  (함수)에 대해서
* 기능을 묶는다.
* 함수는 구현되어 있는 기능을 동작시키고, 결과를 얻는다.
* 
* 1. 예를 들어서 "자판기"라고 생각하면 좋다.
* 
* 2. 동전을 넣고, 원하는 음료수(즉 기능)을 선택(원하는 기능을 실행하고).
* 
* 3. 음료수를 받는다.(반환 받는다.)
* 
* //////////////////////////////////////////////////////////////
* 
* 반환형 함수명(받고싶은 매개변수 (파라미터))
* {//코드블럭
*   원하는 기능을 만들고,
* 
*   // 반환형 return;
* }
* 
* //    함수명도 규칙이 있다.
* //    1. 숫자로 시작할 수 없다.
* //    2. 공백이나 특수문자를 사용할 수 없다.
* //    3. 예약어 불가능
* //    4. 대소문자 구분한다.
* // void : (무치형) 반환 값이 없다.
*/

void Print_HelloWorld()
{
    std::cout << "Hello World!" << std::endl;
}

void Print_Number(int _iNumber, float _fNumber)
{
    std::cout << "정수를 출력 : " << _iNumber << std::endl;
    std::cout << "실수를 출력 : " << _fNumber << std::endl;
}


int AddFunc(int _inum1, int _inum2)
{
    int iResult = (_inum1 + _inum2);


    return iResult;
}

int main(void)
{
    Print_Number(10, 3.14f);
    int iResult = AddFunc(10, 20);

    std::cout <<"정수 출력: " << iResult << std::endl;

    return 0;
}