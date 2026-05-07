#include "pch.h"

/*
* 1. 벽 그리기
* 2. 랜덤한 좌표에 사과(X @) 그리기
* 3. 뱀은 머리로 시작해서 사과를 먹으면 길이가 1씩 증가함
* 4. 뱀은 본인 몸에 붙이치거나 벽에 부딫히면 게임 Over
* 5. 뱀 몸통은 배열이다.
* 6. 게임판은 빙고판이랑 비슷하다.
* 뱀 게임이 무엇인지 알아보기.
*/

typedef struct Postion
{
	int x = 0;
	int y = 0;
}tPostion;

enum class eDir
{
	NONE,
	UP,
	DOWN,
	LEFT,
	RIGHT,
	END
};

const int ROW_SIZE = 8;
const int COL_SIZE = 12;

char SnakeBoard[ROW_SIZE][COL_SIZE] = {};

// 뱀 대가리
tPostion SnakeHead = {};

// 뱀 몸통
const int MAX_SNAKE_LENGTH = 100;
tPostion SnakeBody[MAX_SNAKE_LENGTH] = {};
int SnakeLength = 1; // 초기 길이

// 방향
eDir eCurrentDirection = eDir::NONE;

// 사과 위치
tPostion Apple = {};

// 점수
int Score = 0;
bool bIsGameLoop = false;

void SnakeBoardSetting()
{
	for (int y = 0; y < ROW_SIZE; ++y)
	{
		for (int x = 0; x < COL_SIZE; ++x)
		{
			// 위쪽 벽
			if (y == 0 && x < COL_SIZE)
			{
				SnakeBoard[y][x] = 'B';
			}

			// 왼쪽 벽
			else if (x == 0 && y < ROW_SIZE)
			{
				SnakeBoard[y][x] = 'B';
			}

			// 아래쪽 벽
			else if (y == (ROW_SIZE - 1) && x < COL_SIZE)
			{
				SnakeBoard[y][x] = 'B';
			}

			// 오른쪽 벽
			else if (y < ROW_SIZE && x == (COL_SIZE - 1))
			{
				SnakeBoard[y][x] = 'B';
			}
			else
			{
				SnakeBoard[y][x] = ' ';
			}
		}
	}
}

void CreateApple()
{
	// 랜덤 사과
	bool isValidPos = false;
	while ((!isValidPos) == true)
	{
		// 벽에는 생성되지 않도록 방지
		Apple.x = 1 + rand() % (COL_SIZE - 2);
		Apple.y = 1 + rand() % (ROW_SIZE - 2);

		// 뱀 몸통과 겹치는지 확인
		isValidPos = true;
		for (int i = 0; i < SnakeLength; i++)
		{
			// 몸통과 부딫힘?
			if (Apple.x == SnakeBody[i].x && Apple.y == SnakeBody[i].y)
			{
				isValidPos = false;
				break;
			}
		}
	}

	SnakeBoard[Apple.y][Apple.x] = 'A';
}

void MoveSnake()
{
	// 이전 머리 위치 저장
	tPostion prevHead = SnakeHead;

	// 현재 방향에 따라 머리 이동
	switch (eCurrentDirection)
	{
	case eDir::UP:
	{
		SnakeHead.y--;
		break;
	}
	case eDir::DOWN:
	{
		SnakeHead.y++;
		break;
	}
	case eDir::LEFT:
	{
		SnakeHead.x--;
		break;
	}
	case eDir::RIGHT:
	{
		SnakeHead.x++;
		break;
	}
	default:
	{
		break;
	}
	}

	// 벽과 충돌 검사
	if (SnakeHead.x <= 0 || SnakeHead.x >= COL_SIZE - 1 ||
		SnakeHead.y <= 0 || SnakeHead.y >= ROW_SIZE - 1)
	{
		bIsGameLoop = false;

		system("pause");
		return;
	}

	// 자신의 몸과 충돌 검사
	for (int i = 0; i < SnakeLength - 1; i++)
	{
		if (SnakeHead.x == SnakeBody[i].x && SnakeHead.y == SnakeBody[i].y)
		{
			bIsGameLoop = false;

			system("pause");
			return;
		}
	}

	// 사과를 먹었는지 확인
	bool ateApple = (SnakeHead.x == Apple.x && SnakeHead.y == Apple.y);

	// 뱀 몸통 업데이트
	for (int i = SnakeLength - 1; i > 0; i--)
	{
		SnakeBody[i] = SnakeBody[i - 1];
	}
	SnakeBody[0] = prevHead;

	// 보드 초기화 (벽은 유지)
	for (int y = 1; y < ROW_SIZE - 1; ++y)
	{
		for (int x = 1; x < COL_SIZE - 1; ++x)
		{
			SnakeBoard[y][x] = ' ';
		}
	}

	// 사과를 먹었다면
	if (ateApple == true)
	{
		SnakeLength++;
		Score += 10;
		CreateApple();
	}

	// 사과 그리기
	SnakeBoard[Apple.y][Apple.x] = 'A';

	// 뱀 그리기
	for (int i = 0; i < SnakeLength - 1; i++)
	{
		SnakeBoard[SnakeBody[i].y][SnakeBody[i].x] = 'T';
	}
	SnakeBoard[SnakeHead.y][SnakeHead.x] = 'H';
}

// 처음 뱀 위치 중앙으로
void SnakePostionSetting()
{
	SnakeHead.x = (COL_SIZE / 2);
	SnakeHead.y = (ROW_SIZE / 2);
}

void Draw() 
{
	// 출력만 담당하도록 변경
	for (int y = 0; y < ROW_SIZE; ++y) 
	{
		for (int x = 0; x < COL_SIZE; ++x) 
		{
			std::cout << SnakeBoard[y][x];
		}
		std::cout << std::endl;
	}
}

// 키보드 입력 처리 함수
void ProcessInput()
{
	if (_kbhit())
	{ // 키가 눌렸는지 확인
		char key = _getch();

		switch (key)
		{
		case 'w': case 'W': // 위쪽 화살표
		{
			if (eCurrentDirection != eDir::DOWN) // 현재 아래로 가고 있으면 위로 바로 못 감
			{
				eCurrentDirection = eDir::UP;
			}
			break;
		}
		case 's': case 'S': // 아래쪽 화살표
		{
			if (eCurrentDirection != eDir::UP)
			{
				eCurrentDirection = eDir::DOWN;
			}
			break;
		}
		case 'a': case 'A': // 왼쪽 화살표
		{
			if (eCurrentDirection != eDir::RIGHT)
			{
				eCurrentDirection = eDir::LEFT;
			}
			break;
		}

		case 'd': case 'D':// 오른쪽 화살표
		{

			if (eCurrentDirection != eDir::LEFT)
			{
				eCurrentDirection = eDir::RIGHT;
			}
			break;
		}
		case 27: // ESC 키
		{
			bIsGameLoop = false;
			break;
		}
		default:
		{
			break;
		}
		}
	}
}

int main()
{
	// 난수 초기화
	srand((unsigned int)time(NULL));

	bIsGameLoop = true;
	SnakeBoardSetting();
	SnakePostionSetting();

	// 초기 뱀 몸통 설정
	SnakeBody[0] = SnakeHead;

	// 첫 사과 생성
	CreateApple();

	while (bIsGameLoop) 
	{
		system("cls");

		ProcessInput(); 
		MoveSnake();    
		Draw();         

		Sleep(1000); 
	}
	return 0;
}
