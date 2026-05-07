#pragma once

typedef struct tagPostion
{
	INT m_iPostionX = 0;
	INT m_iPostionY = 0;
}POSTION;

typedef struct Type01
{
	BLOCK_TYPE m_eID = BLOCK_TYPE::TYPE01;

	char arrBlock[BLOCK_WIDTH][BLOCK_HEIGHT] = 
	{
		{'B', ' ', ' ', ' '},
		{'B', ' ', ' ', ' '},
		{'B', ' ', ' ', ' '},
		{'B', ' ', ' ', ' '},
	};


};

typedef struct Type02
{
	BLOCK_TYPE m_eID = BLOCK_TYPE::TYPE02;

	char arrBlock[BLOCK_WIDTH][BLOCK_HEIGHT] =
	{
		{' ', ' ', 'B', ' '},
		{' ', ' ', 'B', ' '},
		{' ', 'B', 'B', 'B'},
		{' ', ' ', ' ', ' '},
	};
};