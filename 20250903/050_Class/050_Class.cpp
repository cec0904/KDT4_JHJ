#include "pch.h"
#include <050_Class/CPerson.h>
#include <050_Class/CInfo.h>

/*
* C++ 객체지향
* Class에 대하여
* 사용자 정의 자료형 중 하나이다.
* 
* 구성
* 클래스 내부에 선언되는 변수나 함수 앞에 멤버라고 붙인다.
* 변수 -> 멤버 변수 (데이터) - 속성
* 함수 -> 멤버 함수 (기능) - 행동
* 
* !!! 객체지향 프로그래밍"의 기본 단위가 된다. 노션에 정리필수
* 1. 캡슐화
* 2. 상속
* 3. 다형성
* 4. 추상화
* 
* 구조체는 기본접근지정자 public, class는 private
* 
* 생성자, 소멸자는 public으로 해줘야 외부에서 생성이 가능하다.
*/

/*
//멤버변수 private
이름
나이
학번
국 영 수
평균 합계

//한번에 입력받고
//각자 입력받기

// 출력 해보기



	*/

int main()
{
    /*{
        CPerson Person01;
        CPerson Person02;

        Person02.SetName("땡떙땡");
        Person02.SetAge(29);

        Person01.PrintMyInfo();
        Person02.PrintMyInfo();
    }*/

    CInfo Info = {};

    Info.SetInfoDesc();

    Info.Print_Info();


    return 0;
}

