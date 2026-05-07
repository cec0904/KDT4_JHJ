#pragma once
#include "GameInfo.h"

//공통된 기능
//배열 초기화
//셔플
//숫자 넣어주면 배열에 표시하기
//빙고체크하기

class CObject
{
	//멤버변수 
private:
	vector<int>		mBingo = {};	//객체가 가지고 있는 빙고판
	int				mBingoCount = 0;		//객체가 완성한 빙고 갯수 
	bool			bIsOpend[BINGOSIZE] = {};

public:
	void Shuffle(int _SuffleCount = DEFAULT_SUFFLECOUNT);	//매개변수 _SuffleCount "디폴트 인자"를 DEFAULT_SUFFLECOUNT 매크로로 지정한다. 

	//빙고를 가져오는 함수가 필요하다. 
	//반환 왼쪽에 const를 붙여주면 상수화한 반환값을 가져가게 된다. 
	const vector<int>& GetBingoData()	//받아갈때 수정 불가능한 레퍼런스 타입으로 반환해준다. 
	{
		return mBingo;
	}

	int GetBingoCount()
	{
		return mBingoCount;
	}
	
	//정수 매개변수로 받는 함수를 만들건데
	// 마킹이 성공하면 반환값 true  -> 그 해당 숫자 마킹하기 
	// 이미 마킹되어있어서 마킹을 안했으면 false 
	//
	bool BingoMarking(const int& _input);

	//중복 검사하는 함수이다. 
	// 중복이 되면 반환값 -88
	// 중복이 아니면 해당 배열 인덱스 반환 
	int CheckDuplicate(const int& _input);

	// 빙고 확인 함수
	void Ready_CheckBingo();


public:
	CObject();
	virtual ~CObject();
};

