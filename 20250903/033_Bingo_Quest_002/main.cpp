#include <Windows.h>
#include <iostream>
//////////////// 2번째 연습(함수화)
////////////////

using namespace std;

#define NO_EVENT	0
#define EVENT		1
#define SAFE_DELETE(p) if(p == nullptr) {delete p; p = nullptr;}

const	int BINGO_BOARD_SIZE = 25;
const	int ROW = 5;
const	int COL = 5;
const	int BINGO_LENGTH = 12;

typedef struct _tagBingoInfo
{
	int		iSelectValue = 0;
	int		iBingoCount = 0;
	int		iBingoCheckCount = 0;

	bool bIsOpen[5][5] =
	{
		false,
	};

	bool bIsBingo[12] =
	{
		false,
	};

	bool	bIsGameLoop = false;

}BINGOIFO, *pBINGO_INFO;

void	Initialize(int _arrBingoBoard[][5], pBINGO_INFO _pBingoInfo);

void	SetArraySetting(int _arrBingoBoard[][5]);
void	SetSuffle(int _arrBingoBoard[][5]);

int		Update(int _arrBingoBoard[][5], pBINGO_INFO _pBingoInfo);
void	BoardPrint(int _arrBingoBoard[][5], pBINGO_INFO _pBingoInfo);

void	Set_InputValue(pBINGO_INFO _pBingoInfo);
int		Scan_BingoFlags(int _arrBingoBoard[][5], pBINGO_INFO _pBingoInfo);
void	Ready_CheckSystem(pBINGO_INFO _pBingoInfo);

int main()
{
	srand((UINT)time(NULL));

	int		arrBingoBoard[ROW][COL] = {};
	static	pBINGO_INFO	pBingoInfo = new BINGOIFO();

	Initialize(arrBingoBoard, pBingoInfo);

	while (pBingoInfo->bIsGameLoop == true)
	{
		Update(arrBingoBoard, pBingoInfo);
	}

	SAFE_DELETE(pBingoInfo);
	return 0;
}

void Initialize(int _arrBingoBoard[][5], pBINGO_INFO _pBingoInfo)
{
	_pBingoInfo->bIsGameLoop = true;
	SetArraySetting(_arrBingoBoard);
	SetSuffle(_arrBingoBoard);
}

void SetArraySetting(int _arrBingoBoard[][5])
{
	{
		for (int y = 0; y < ROW; ++y)
		{
			for (int x = 0; x < COL; ++x)
			{
				_arrBingoBoard[y][x] = (y * COL) + x + 1;
			}
		}
	}
}

void SetSuffle(int _arrBingoBoard[][5])
{
	for (int y = 4; y > 0; --y)
	{
		for (int x = 4; x > 0; --x)
		{
			int i = rand() % (y + 1);
			int j = rand() % (x + 1);

			int iTemp = _arrBingoBoard[y][x];
			_arrBingoBoard[y][x] = _arrBingoBoard[i][j];
			_arrBingoBoard[i][j] = iTemp;
		}
	}
}

int Update(int _arrBingoBoard[][5], pBINGO_INFO _pBingoInfo)
{
	BoardPrint(_arrBingoBoard, _pBingoInfo);
	Set_InputValue(_pBingoInfo);
	Scan_BingoFlags(_arrBingoBoard, _pBingoInfo);
	Ready_CheckSystem(_pBingoInfo);
	return NO_EVENT;
}

void BoardPrint(int _arrBingoBoard[][5], pBINGO_INFO _pBingoInfo)
{
	system("cls");
	std::cout << "======================================================" << std::endl;
	for (int y = 0; y < ROW; ++y)
	{
		for (int x = 0; x < COL; ++x)
		{
			std::cout << _arrBingoBoard[y][x] << "\t";
		}
		std::cout << std::endl;
	}
	std::cout << "======================================================" << std::endl;

	std::cout << "빙고 수 : " << _pBingoInfo->iBingoCount << std::endl;

	for (int y = 0; y < ROW; ++y)
	{
		for (int x = 0; x < COL; ++x)
		{
			if (_pBingoInfo->bIsOpen[y][x] == false)
			{
				std::cout << '*' << "\t";
			}
			else if (_pBingoInfo->bIsOpen[y][x] == true)
			{
				std::cout << _arrBingoBoard[y][x] << "\t";
			}

		}
		std::cout << std::endl;
		std::cout << std::endl;
	}
}

void Set_InputValue(pBINGO_INFO _pBingoInfo)
{
	std::cout << "값을 입력해주세요";
	std::cout << ">> ";
	std::cin >> _pBingoInfo->iSelectValue;
}

int Scan_BingoFlags(int _arrBingoBoard[][5], pBINGO_INFO _pBingoInfo)
{
	for (int y = 0; y < ROW; ++y)
	{
		for (int x = 0; x < COL; ++x)
		{
			// 내가 입력한 값 중에 배열을 뒤져서 있다면 bool 값을 true;
			if (_pBingoInfo->iSelectValue == _arrBingoBoard[y][x])
			{
				_pBingoInfo->bIsOpen[y][x] = true;
			}
		}
	}

	return NO_EVENT;
}

void Ready_CheckSystem(pBINGO_INFO _pBingoInfo)
{
	// 빙고 카운트 초기화
	_pBingoInfo->iBingoCount = 0;

	// 가로 빙고 확인
	for (int y = 0; y < ROW; ++y)
	{
		_pBingoInfo->iBingoCheckCount = 0;
		for (int x = 0; x < COL; ++x)
		{
			if (_pBingoInfo->bIsOpen[y][x] == true)
			{
				++_pBingoInfo->iBingoCheckCount;
			}
		}

		// 한 행이 모두 열려있으면 빙고
		if (_pBingoInfo->iBingoCheckCount == COL)
		{
			_pBingoInfo->bIsBingo[y] = true; // 가로 빙고 0~4
		}
	}

	// 세로 빙고 확인
	for (int x = 0; x < COL; ++x)
	{
		_pBingoInfo->iBingoCheckCount = 0;
		for (int y = 0; y < ROW; ++y)
		{
			if (_pBingoInfo->bIsOpen[y][x] == true)
			{
				++_pBingoInfo->iBingoCheckCount;
			}
		}

		// 한 열이 모두 열려있으면 빙고
		if (_pBingoInfo->iBingoCheckCount == ROW)
		{
			_pBingoInfo->bIsBingo[5 + x] = true; // 세로 빙고 5~9
		}
	}

	// 대각선 빙고 확인 (왼쪽 위 -> 오른쪽 아래)
	_pBingoInfo->iBingoCheckCount = 0;
	for (int i = 0; i < ROW; ++i)
	{
		//// [0][0] [0][1]	[0][2]....
		//// [1][0]	[1][1]	[1][2]
		//// [2][0]	[2][1]	[2][2].....



		if (_pBingoInfo->bIsOpen[i][i] == true)
		{
			++_pBingoInfo->iBingoCheckCount;
		}
	}
	if (_pBingoInfo->iBingoCheckCount == ROW)
	{
		_pBingoInfo->bIsBingo[10] = true; // 대각선 빙고 10
	}

	// 대각선 빙고 확인 (오른쪽 위 -> 왼쪽 아래)
	_pBingoInfo->iBingoCheckCount = 0;

	//// [0][0] [0][1] [0][2] [0][3] [0][4] [0][5] ....
	//// [1][0] [1][1] [1][2] [1][3] [1][4] [1][5]
	//// [2][0] [2][1] [2][2] [2][3] [2][4] [2][5]

	for (int i = 0; i < ROW; ++i)
	{
		if (_pBingoInfo->bIsOpen[i][COL - 1 - i] == true)
		{
			++_pBingoInfo->iBingoCheckCount;
		}
	}
	if (_pBingoInfo->iBingoCheckCount == ROW)
	{
		_pBingoInfo->bIsBingo[11] = true; // 대각선 빙고 11
	}

	// 총 빙고 수 계산
	for (int i = 0; i < BINGO_LENGTH; ++i)
	{
		if (_pBingoInfo->bIsBingo[i] == true)
		{
			++_pBingoInfo->iBingoCount;
		}
		
		// 승리 조건 체크
		if (_pBingoInfo->iBingoCount == 5)
		{
			std::cout << "게임 끝" << std::endl;
			system("pause");
			exit(0);
		}
	}
}