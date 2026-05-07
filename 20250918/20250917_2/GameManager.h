#pragma once
#include "GameInfo.h"

//게임을 관리하는 클래스다
class CGameManager
{
private:
	//게임이 진행중인지 확인하는 멤버 변수 
	bool mIsGameLoop = true;
	int mInputNumber = INIT_INPUT_NUMBER;
	int mAI_InputNumber = INIT_INPUT_NUMBER;
	//이렇게 각각 들고있을수도 있다. 
	//class CPlayer* player;
	//class CAi* Ai;

	vector<class CObject*> mObjects;	//전방선언



private:
	//초기화 해준는 함수
	bool Init();		
	//게임 업데이트 해주는 함수 
	void Update();
	//게임 그려주는 함수 
	void Draw();
	//게임 종료시 실행 시키는 함수 
	void Release();

	///////////////
	//빙고판 그려주는 함수 
	void PrintBingoBoard();
	FINISH_TYPE FinishCheck();
	//입력받기 함수 
	FINISH_TYPE Input();
	FINISH_TYPE AI_Input();
	//중복 숫자 검사 

	// 빙고 확인 함수
	void Ready_CheckBingo();



public:
	//게임 실행 함수 
	void Run();






private:
	CGameManager();
	~CGameManager();
	
public:
	static CGameManager* GetInst()
	{
		static CGameManager Instance;
		return &Instance;
	}

};

