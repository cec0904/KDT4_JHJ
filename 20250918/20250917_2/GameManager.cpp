#include "GameManager.h"

#include "Player.h"
#include "Ai.h"

CGameManager::CGameManager()
	: mIsGameLoop(true),
	mInputNumber(INIT_INPUT_NUMBER)
{
	//소멸자 
}

CGameManager::~CGameManager()
{
	//소멸자
}

void CGameManager::Run()
{
	//게임을 실행한다. 
	if (!Init() == true)
	{
		MSG_ERR_BOX("초기화에 실패했습니다!");
	}

	while (mIsGameLoop)
	{
		//게임 실행 
		Update();	//게임 로직 업데이트
		Draw();		//게임 콘솔에 그리기 
	}

	//게임 종료 후 해제 할거 있으면 여기서 해주겠다. 
	Release();
}

bool CGameManager::Init()
{
	srand((unsigned int)time(0));

	mObjects.resize(ENUM_CLASS(ObjType::MAX));

	mObjects[ENUM_CLASS(ObjType::PLAYER)] = new CPlayer;
	mObjects[ENUM_CLASS(ObjType::AI)] = new CAi;

	size_t iLoopCount = ENUM_CLASS(ObjType::MAX);

	for (size_t i = 0; i < iLoopCount; ++i)
	{
		if (mObjects[i] == nullptr)
		{
			return false;
		}
	}

	return true;
}

void CGameManager::Update()	// 빙고 검사 하기!!
{
	//해줄거다.
	CPlayer* pPayer = dynamic_cast<CPlayer*>(mObjects[ENUM_CLASS(ObjType::PLAYER)]);
	pPayer->BingoMarking(mInputNumber);
	pPayer->Ready_CheckBingo();

	CAi* pAi = dynamic_cast<CAi*>(mObjects[ENUM_CLASS(ObjType::AI)]);
	pAi->BingoMarking(mAI_InputNumber);
	pAi->Ready_CheckBingo();

}

void CGameManager::Draw()
{
	system("cls");

	PrintBingoBoard();

	if (FinishCheck() != FINISH_TYPE::NONE)
	{
		mIsGameLoop = false;
		return;
	}

	//Input 
	if (Input() == FINISH_TYPE::GAMEFINISH)
	{
		mIsGameLoop = false;
		return;
	}

	if (AI_Input() != FINISH_TYPE::NONE)
	{
		// 뭐가 문제가 있는 거임.
		MSG_ERR_BOX("나오면 안될 것이 나와버렸다...");
		return;
	}
}

void CGameManager::Release()
{

}

void CGameManager::PrintBingoBoard()
{
	CPlayer* pPlayer = dynamic_cast<CPlayer*>(mObjects[ENUM_CLASS(ObjType::PLAYER)]);
	CAi* pAI = dynamic_cast<CAi*>(mObjects[ENUM_CLASS(ObjType::AI)]);


	//	함수 호출도 비용이다. 
	// 반복 호출보다는 지역변수로 받아두는게 더 좋다.
	const vector<int>& PlayerBingo =  pPlayer->GetBingoData();
	const vector<int>& AIBingo = pAI->GetBingoData();
	

	//출력 
	cout << "================ 플레이어 ========================== 적 =======================" << endl;
	for (int i = 0; i < 5; ++i) // i 는 행
	{
		//플레이어 
		for (int j = 0; j < 5; ++j) // j 는 열 
		{

			if (PlayerBingo[i * 5 + j] == INT_MAX)
			{
				cout << "*\t";
			}
			else
			{
				cout << PlayerBingo[i * 5 + j] << "\t";
			}
		}

		///경계선 그려주기 
		cout << "||\t";

		//적 AI 
		for (int j = 0; j < 5; ++j) // j 는 열 
		{

			if (AIBingo[i * 5 + j] == INT_MAX)
			{
				cout << "*\t";
			}
			else
			{
				cout << AIBingo[i * 5 + j] << "\t";
			}
		}
		cout << endl;//줄바꿈
	}

	// 결과 출력 
	cout << "빙고 갯수 : " << pPlayer->GetBingoCount();
	cout << "\t\t\t\t\t빙고 갯수 : " << pAI->GetBingoCount() << endl;
}

FINISH_TYPE CGameManager::FinishCheck()
{
	int PlayerBingoCount = mObjects[(int)ObjType::PLAYER]->GetBingoCount();
	int AiBingoCount = mObjects[(int)ObjType::AI]->GetBingoCount();

	//5빙고 완성!!!!!
	if (PlayerBingoCount >= 5 && AiBingoCount >= 5)
	{
		cout << "무승부입니다. 게임을 종료합니다." << endl;
		system("pause");
		return FINISH_TYPE::Draw;
	}
	else if (PlayerBingoCount >= 5)
	{
		//게임 종료 
		cout << "승리하셨습니다!! 게임을 종료합니다." << endl;
		system("pause");
		return FINISH_TYPE::PlayerWIn;
	}
	//AI 꺼 
	else if (AiBingoCount >= 5)
	{
		//게임 종료 
		cout << "패배하였습니다ㅜㅜ 게임을 종료합니다." << endl;
		system("pause");
		return FINISH_TYPE::AIWin;
	}

	return FINISH_TYPE::NONE;
}

FINISH_TYPE CGameManager::Input()
{
	int input = 0;
	while (true)
	{
		cout << "숫자를 입력하세요 (0 입력하면 종료): ";
		cin >> input;

		if (input == 0)
		{
			cout << "게임을 종료합니다." << endl;
			system("pause");
			return FINISH_TYPE::GAMEFINISH;
		}
		else if (input <= 0 || input > 25)	// 1보다 작거나 또는 25보다 크면
		{
			cout << "잘못된 입력입니다. 다시 입력해주세요." << endl;
			system("pause");
			continue;
		}
		else if (mObjects[ENUM_CLASS(ObjType::PLAYER)]->CheckDuplicate(input) == DUPLICATE_NUMBER)
		{
			cout << "중복된 입력 입니다. 다시 입력해주세요." << endl;
			system("pause");
			continue;
		}
		//중복된 숫자 다시 입력받아야하는가? 

		mInputNumber = input;

		return FINISH_TYPE::NONE;
	}
}

FINISH_TYPE CGameManager::AI_Input()
{
	int input = 0;
	while (true)
	{
		input = RANDOM_FUNCTION(BINGOSIZE);
		
		if (mObjects[ENUM_CLASS(ObjType::AI)]->CheckDuplicate(input) == DUPLICATE_NUMBER)
		{
			continue;
		}
		else
		{
			// 응~ 중복 안됨!
			break;
		}
	}
	// 중복 된 것이 아니야!
	mAI_InputNumber = input;

	return FINISH_TYPE::NONE;
}

