#pragma once
/*
ctrl + k, k => 북마크
ctrl + k, n => 북마크 이동

ctrl + k, d => 문단 정리

ctrl + k,o => 소스파일이랑 헤더 왔다갔다하기

ctrl + k, c => 선택영역 주석
ctrl + k, u => 선택영역 주석 풀기
*/

// 미리 컴파일된 헤더
#include <iostream>	// 입출력용
#include <vector>	// 자료구조 컨테이너에서 가변배열
#include <string>	// 문자열 
#include <Windows.h>

// 시간 관련 기능을 사용할수있다. 

using std::cout;
using std::cin;
using std::endl;
using std::vector;
using std::string;


#include <assert.h>	// 개발할때 문제가 생기면 프로그램에 경고를 띄운다. 

//매크로 
#define BINGOSIZE 25
#define DEFAULT_SUFFLECOUNT 100
#define INIT_INPUT_NUMBER -99
#define DUPLICATE_NUMBER -88
#define ROW_SIZE 5
#define COL_SIZE 5
#define ENUM_CLASS(EnumClass) static_cast<int>(EnumClass)

#define MSG_ERR_BOX(Message) MessageBox(nullptr, TEXT(Message), TEXT(Message), MB_ICONERROR | MB_OK); \
assert(0)

#define RANDOM_FUNCTION(Value) ((rand() % Value) + 1) // 1 ~ 25

//enum
enum class eObjectType
{
	PLAYER = 0,
	AI,
	MAX	//끝 숫자를 이용해서 배열의 크기를 정할수도 있다.
};

using ObjType = eObjectType;

enum eFinishResultType
{
	NONE,	//결과가 안나왔을때 
	PlayerWIn,	//플레이어가 이겼을때 
	AIWin,	// AI가 이겼을때 
	Draw,	//무승부
	GAMEFINISH	//게임 종료 
};

using FINISH_TYPE = eFinishResultType;
