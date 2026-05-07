#include "Object.h"




CObject::CObject() :
	mBingoCount(0)
{
	//배열 초기화
	mBingo.resize(25);	//reserve 랑 차이 기억해두기
	for (int i = 0; i < 25; ++i)
	{
		mBingo[i] = i + 1;	//1~ 25까지 숫자로 초기화 해준다. 
	}

	//셔플 해준다.
	Shuffle();

}

CObject::~CObject()
{
}

void CObject::Shuffle(int _SuffleCount)
{
	for (int i = 0; i < _SuffleCount; ++i)
	{
		int RandomIndex1 = rand() % BINGOSIZE;
		int RandomIndex2 = rand() % BINGOSIZE;
		int temp = 0;

		//스왑 
		temp = mBingo[RandomIndex1];
		mBingo[RandomIndex1] = mBingo[RandomIndex2];
		mBingo[RandomIndex2] = temp;
	}
}


bool CObject::BingoMarking(const int& _input)
{
	//들어온 숫자가 배열에 있는지 검사하고
	int index = CheckDuplicate(_input);
	if (index != DUPLICATE_NUMBER)
	{
		//숫자가 있으면 값을 INTMAX 로 변경
		mBingo[index] = INT_MAX;
		return true;
	}
	//중복 숫자면 false 
	return false;
}

int CObject::CheckDuplicate(const int& _input)
{
	//들어온 숫자가 배열에 있는지 검사하고
	for (int i = 0; i < BINGOSIZE; ++i)
	{
		if (mBingo[i] == _input)
		{
			return i;
		}
	}
	return DUPLICATE_NUMBER;
}

void CObject::Ready_CheckBingo()
{
	size_t iTempOpenValue = INT_MAX;

	// 빙고 시스템
	{
		for (int y = 0; y < BINGOSIZE; ++y)
		{
			if (iTempOpenValue == this->mBingo[y])
			{
				this->bIsOpend[y] = true;
			}
		}
		// 빙고 카운트 초기화
		mBingoCount = 0;

		// 1. 행 체크 (5가지 경우)
		for (int row = 0; row < ROW_SIZE; ++row)
		{
			bool isRowComplete = true;
			for (int col = 0; col < COL_SIZE; ++col)
			{
				int index = row * COL_SIZE + col;
				if (!bIsOpend[index])
				{
					isRowComplete = false;
					break;
				}
			}
			if (isRowComplete)
			{
				++mBingoCount;
			}
		}

		// 2. 열 체크 (5가지 경우)
		for (int col = 0; col < COL_SIZE; ++col)
		{
			bool isColComplete = true;
			for (int row = 0; row < ROW_SIZE; ++row)
			{
				int index = row * COL_SIZE + col;
				if (!bIsOpend[index])
				{
					isColComplete = false;
					break;
				}
			}
			if (isColComplete)
			{
				++mBingoCount;
			}
		}


		// 3. 주 대각선 체크 (왼쪽 위 -> 오른쪽 아래)
		bool isMainDiagComplete = true;
		for (int i = 0; i < ROW_SIZE; ++i)
		{
			int index = i * COL_SIZE + i; // (0,0), (1,1), (2,2), (3,3), (4,4)
			if (!bIsOpend[index])
			{
				isMainDiagComplete = false;
				break;
			}
		}
		if (isMainDiagComplete)
		{
			++mBingoCount;
		}

		// 4. 부 대각선 체크 (오른쪽 위 -> 왼쪽 아래)
		bool isSubDiagComplete = true;
		for (int i = 0; i < ROW_SIZE; ++i)
		{
			int index = i * COL_SIZE + (COL_SIZE - 1 - i); // (0,4), (1,3), (2,2), (3,1), (4,0)
			if (!bIsOpend[index])
			{
				isSubDiagComplete = false;
				break;
			}
		}
		if (isSubDiagComplete)
		{
			++mBingoCount;
		}
	}

	
}
